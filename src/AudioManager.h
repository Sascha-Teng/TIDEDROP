#pragma once

#include <array>
#include <cstddef>
#include "raylib.h"

enum class Cue
{
    Cursor, Confirm, Step, Rotate, Hold, Lock, Drop, Select,
    Clear, Bonus, Over, Pause, Count
};

// Owns the audio device and all playback resources for one application session.
class AudioManager
{
public:
    AudioManager();
    ~AudioManager();
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    void play(Cue cue, float pitch = 1.0f);
    void toggleMute();
    void update(float deltaTime, bool playing, bool paused, bool gameOver);

private:
    struct Track
    {
        Music stream{};
        float volume = 0.0f;
    };

    Track menu;
    Track match;
    std::array<Sound, static_cast<std::size_t>(Cue::Count)> sounds{};
    bool ready = false;
    bool muted = false;
    double nextStep = 0.0;

    static void fade(Track& track, float target, float step);
};
