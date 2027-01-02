#include "AudioManager.h"

#include <algorithm>
#include <string>

namespace
{
    struct Sample
    {
        const char* name;
        float volume;
    };

    // Same order as Cue. Repeated actions stay quieter than rewards.
    constexpr Sample SAMPLES[] = {
        {"cursor.wav", 0.22f}, {"confirm.wav", 0.29f},
        {"step.wav",   0.16f}, {"rotate.wav",  0.22f},
        {"hold.wav",   0.25f}, {"lock.wav",    0.31f},
        {"drop.wav",   0.48f}, {"select.wav",  0.24f},
        {"clear.wav",  0.32f}, {"bonus.wav",   0.29f},
        {"over.wav",   0.31f}, {"pause.wav",   0.21f}
    };
    static_assert(sizeof(SAMPLES) / sizeof(Sample) == static_cast<std::size_t>(Cue::Count));

    std::string audioPath(const char* name)
    {
        const std::string relative = std::string("assets/audio/") + name;
        const std::string path = std::string(GetApplicationDirectory()) + relative;
        return FileExists(path.c_str()) ? path : relative;
    }

    Music loadTrack(const char* name)
    {
        const std::string path = audioPath(name);
        if (!FileExists(path.c_str())) return {};
        Music stream = LoadMusicStream(path.c_str());
        stream.looping = true;
        return stream;
    }
}

AudioManager::AudioManager()
{
    InitAudioDevice();
    ready = IsAudioDeviceReady();
    if (!ready)
    {
        TraceLog(LOG_WARNING, "Audio device unavailable. Playing silently.");
        return;
    }

    menu.stream = loadTrack("pier.ogg");
    match.stream = loadTrack("tide.ogg");
    bool missing = !IsMusicValid(menu.stream) || !IsMusicValid(match.stream);
    for (std::size_t i = 0; i < sounds.size(); ++i)
    {
        const auto path = audioPath(SAMPLES[i].name);
        if (FileExists(path.c_str())) sounds[i] = LoadSound(path.c_str());
        if (IsSoundValid(sounds[i]))
            SetSoundVolume(sounds[i], SAMPLES[i].volume);
        else
            missing = true;
    }
    if (missing) TraceLog(LOG_WARNING, "Some audio assets are unavailable.");
}

AudioManager::~AudioManager()
{
    if (!ready) return;
    for (const auto& sound : sounds)
        if (IsSoundValid(sound)) UnloadSound(sound);
    if (IsMusicValid(menu.stream)) UnloadMusicStream(menu.stream);
    if (IsMusicValid(match.stream)) UnloadMusicStream(match.stream);
    CloseAudioDevice();
}

void AudioManager::toggleMute()
{
    if (!ready) return;
    muted = !muted;
    SetMasterVolume(muted ? 0.0f : 1.0f);
    SetWindowTitle(muted ? "TIDEDROP  [M: Unmute]" : "TIDEDROP");
}

void AudioManager::play(Cue cue, float pitch)
{
    const auto i = static_cast<std::size_t>(cue);
    if (!ready || muted || i >= sounds.size() || !IsSoundValid(sounds[i])) return;

    if (cue == Cue::Step)
    {
        const double now = GetTime();
        if (now < nextStep) return;
        nextStep = now + 0.095;
    }
    SetSoundPitch(sounds[i], pitch);
    PlaySound(sounds[i]);
}

void AudioManager::fade(Track& track, float target, float step)
{
    if (!IsMusicValid(track.stream)) return;
    if (track.volume == 0.0f)
    {
        if (target == 0.0f || step == 0.0f) return;
        SetMusicVolume(track.stream, 0.0f);
        PlayMusicStream(track.stream);
    }

    track.volume = std::clamp(target, track.volume - step, track.volume + step);
    SetMusicVolume(track.stream, track.volume);
    if (track.volume == 0.0f)
        StopMusicStream(track.stream);
    else
        UpdateMusicStream(track.stream);
}

void AudioManager::update(float deltaTime, bool playing, bool paused, bool gameOver)
{
    if (!ready) return;

    const float step = std::clamp(deltaTime, 0.0f, 0.1f);
    const float matchVolume = (paused || gameOver) ? 0.11f : 0.45f;
    fade(menu, playing ? 0.0f : 0.47f, step);
    fade(match, playing ? matchVolume : 0.0f, step);
}
