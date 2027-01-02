"""Build only the pre-art game. Run in the Actions workspace, outside game/."""
import hashlib
import os
import platform
import shutil
import subprocess
import sys
import xml.etree.ElementTree as ET
import zipfile
from pathlib import Path

BLUE = "fce4eebea4bc75824a0922d32e9d4a1d9d0de2b2"
TESTS = {"BoardTest", "PieceTest", "GameTest", "PieceGeneratorTest",
         "GameTimingTest", "CooperativeModeTest", "RecordManagerTest"}


def run(*args):
    subprocess.run(args, check=True)


def check_tests(report):
    cases = ET.parse(report).findall(".//testcase")
    passed = {t.get("name") for t in cases
              if not any(t.find(kind) is not None for kind in ("skipped", "failure", "error"))}
    if len(cases) != len(TESTS) or passed != TESTS:
        raise RuntimeError(f"Expected seven passing tests. Missing: {TESTS - passed}")


def windows_package(exe):
    # The x64 PE machine type is 0x8664. Static MSVC runtime avoids extra installers.
    data = exe.read_bytes()
    offset = int.from_bytes(data[60:64], "little")
    if data[:2] != b"MZ" or data[offset:offset + 6] != b"PE\0\0\x64\x86":
        raise RuntimeError("Expected an x64 Windows executable")
    if any(dll in data.lower() for dll in (b"vcruntime140", b"msvcp140", b"raylib.dll")):
        raise RuntimeError("Unexpected dynamic runtime dependency")
    archive = Path("dist/TIDEDROP-Blue-Windows-x64.zip")
    with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED) as z:
        z.write(exe, "TIDEDROP-Blue/TIDEDROP-Blue.exe")
        z.write("raylib/LICENSE", "TIDEDROP-Blue/raylib-LICENSE.txt")
        z.writestr("TIDEDROP-Blue/README.txt",
                   "TIDEDROP Blue | " + BLUE + "\r\n"
                   "Extract the entire folder to a writable location, then run TIDEDROP-Blue.exe.\r\n"
                   "Up/Down and Enter: menu. Esc: return. Results use records.txt in the working directory.\r\n")
    with zipfile.ZipFile(archive) as z:
        if z.testzip() is not None or z.read("TIDEDROP-Blue/TIDEDROP-Blue.exe") != data:
            raise RuntimeError("ZIP verification failed")
    digest = hashlib.sha256(archive.read_bytes()).hexdigest()
    Path("dist/SHA256SUMS.txt").write_text(f"{digest}  {archive.name}\n", encoding="ascii")


def main():
    commit = subprocess.check_output(["git", "-C", "game", "rev-parse", "HEAD"], text=True).strip()
    if commit != BLUE or os.environ["BLUE_COMMIT"] != BLUE:
        raise RuntimeError(f"Wrong source commit: {commit}")
    print(f"Building TIDEDROP Blue from {commit}", flush=True)
    flags = ["-DCMAKE_BUILD_TYPE=Release", "-DBUILD_SHARED_LIBS=OFF",
             "-DCMAKE_POLICY_VERSION_MINIMUM=3.5",
             "-DFETCHCONTENT_SOURCE_DIR_RAYLIB=" + Path("raylib").resolve().as_posix()]
    if sys.platform == "win32":
        flags += ["-G", "Visual Studio 17 2022", "-A", "x64",
                  "-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded",
                  "-DCMAKE_CXX_FLAGS_RELEASE=/O2 /UNDEBUG /utf-8"]
    elif sys.platform == "darwin" and platform.machine() == "arm64":
        flags += ["-DCMAKE_OSX_ARCHITECTURES=arm64", "-DCMAKE_OSX_DEPLOYMENT_TARGET=13.0",
                  "-DCMAKE_CXX_FLAGS_RELEASE=-O3 -UNDEBUG"]
    else:
        raise RuntimeError("Expected Windows x64 or macOS arm64")
    run("cmake", "-S", "game", "-B", "build", *flags)
    run("cmake", "--build", "build", "--config", "Release", "--parallel", "3")
    report = Path("build/tests.xml").resolve()
    run("ctest", "--test-dir", "build", "-C", "Release", "--output-on-failure",
        "--no-tests=error", "--output-junit", str(report))
    check_tests(report)
    Path("dist").mkdir(exist_ok=True)
    shutil.copyfile(report, "dist/tests.xml")
    Path("dist/VERSION.txt").write_text(f"TIDEDROP Blue\nGame commit: {commit}\n"
                                        f"Workflow commit: {os.environ['GITHUB_SHA']}\n"
                                        "raylib 5.5\n7/7 tests passed\n", encoding="ascii")
    if sys.platform == "win32":
        windows_package(Path("build/Release/tidedrop.exe"))


if __name__ == "__main__":
    main()
