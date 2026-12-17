
#include <sao/audio/audio_manager.hpp>

#include <SDL.h>

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>

extern void test_result(const char* name, bool passed);

namespace {

void write_u16(std::ofstream& file, std::uint16_t value) {
    file.put(static_cast<char>(value & 0xFF));
    file.put(static_cast<char>((value >> 8) & 0xFF));
}

void write_u32(std::ofstream& file, std::uint32_t value) {
    file.put(static_cast<char>(value & 0xFF));
    file.put(static_cast<char>((value >> 8) & 0xFF));
    file.put(static_cast<char>((value >> 16) & 0xFF));
    file.put(static_cast<char>((value >> 24) & 0xFF));
}

bool create_test_wav(const std::string& path) {
    constexpr std::uint32_t sample_rate = 22050;
    constexpr std::uint16_t channels = 1;
    constexpr std::uint16_t bits_per_sample = 16;
    constexpr std::uint32_t sample_count = 5512;
    constexpr std::uint32_t data_size =
        sample_count * channels * (bits_per_sample / 8);

    std::ofstream file(path, std::ios::binary);

    if (!file) {
        return false;
    }

    file.write("RIFF", 4);
    write_u32(file, 36 + data_size);
    file.write("WAVE", 4);

    file.write("fmt ", 4);
    write_u32(file, 16);
    write_u16(file, 1);
    write_u16(file, channels);
    write_u32(file, sample_rate);
    write_u32(file, sample_rate * channels * (bits_per_sample / 8));
    write_u16(file, channels * (bits_per_sample / 8));
    write_u16(file, bits_per_sample);

    file.write("data", 4);
    write_u32(file, data_size);

    // Silent PCM samples.
    for (std::uint32_t i = 0; i < sample_count; ++i) {
        write_u16(file, 0);
    }

    return file.good();
}

}

void run_audio_tests() {
    // Select the dummy audio driver for automated testing.
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);

    const std::string directory = "sao_test_audio";
    std::filesystem::create_directories(directory);

    const std::string wav_path =
        (std::filesystem::path(directory) / "test.wav").string();

    const bool fixture_created = create_test_wav(wav_path);

    test_result("WAV test fixture generated", fixture_created);

    if (!fixture_created) {
        std::filesystem::remove_all(directory);
        return;
    }

    sao::AudioManager audio;

    test_result(
        "Audio manager starts uninitialized",
        !audio.is_initialized()
    );

    test_result(
        "Audio manager initializes",
        audio.initialize()
    );

    if (!audio.is_initialized()) {
        std::filesystem::remove_all(directory);
        return;
    }

    test_result(
        "Audio manager reports initialized",
        audio.is_initialized()
    );

    test_result(
        "Duplicate audio initialization rejected",
        !audio.initialize()
    );

    test_result(
        "Missing sound rejected",
        !audio.load_sound("missing.wav")
    );

    test_result(
        "Missing music rejected",
        !audio.load_music("missing.mp3")
    );

    test_result(
        "Empty sound path rejected",
        !audio.load_sound("")
    );

    test_result(
        "WAV sound loads",
        audio.load_sound(wav_path)
    );

    test_result(
        "Sound is cached",
        audio.get_sound_count() == 1
    );

    test_result(
        "Loading cached sound succeeds",
        audio.load_sound(wav_path)
    );

    test_result(
        "Cached sound is not duplicated",
        audio.get_sound_count() == 1
    );

    const int first_channel = audio.play_sound(wav_path);

    test_result(
        "WAV sound plays",
        first_channel >= 0
    );

    const int second_channel = audio.play_sound(wav_path);

    test_result(
        "Multiple sound effects can play",
        second_channel >= 0 &&
        second_channel != first_channel
    );

    test_result(
        "Invalid sound loop count rejected",
        audio.play_sound(wav_path, -1) == -1
    );

    // Volume controls and clamping.
    audio.set_master_volume(0.5f);
    audio.set_music_volume(0.7f);
    audio.set_sound_volume(0.8f);

    test_result(
        "Master volume setting",
        audio.get_master_volume() == 0.5f
    );

    test_result(
        "Music volume setting",
        audio.get_music_volume() == 0.7f
    );

    test_result(
        "Sound volume setting",
        audio.get_sound_volume() == 0.8f
    );

    audio.set_master_volume(2.0f);

    test_result(
        "Master volume upper clamp",
        audio.get_master_volume() == 1.0f
    );

    audio.set_sound_volume(-1.0f);

    test_result(
        "Sound volume lower clamp",
        audio.get_sound_volume() == 0.0f
    );

    // Music controls must be safe without an active music track.
    audio.pause_music();
    audio.resume_music();
    audio.stop_music();

    test_result(
        "Music reports stopped when inactive",
        !audio.is_music_playing()
    );

    test_result(
        "Music reports unpaused when inactive",
        !audio.is_music_paused()
    );

    audio.unload_sound(wav_path);

    test_result(
        "Sound unloads",
        audio.get_sound_count() == 0
    );

    audio.clear();

    test_result(
        "Audio manager clears resources",
        audio.get_sound_count() == 0 &&
        audio.get_music_count() == 0
    );

    audio.shutdown();

    test_result(
        "Audio manager shuts down",
        !audio.is_initialized()
    );

    std::filesystem::remove_all(directory);
}
