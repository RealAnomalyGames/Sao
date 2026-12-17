#pragma once

#include <string>
#include <unordered_map>

#include <SDL_mixer.h>

namespace sao {

class AudioManager {
public:
    struct Config {
        int frequency = 44100;
        unsigned short format = MIX_DEFAULT_FORMAT;
        int channels = 2;
        int chunk_size = 2048;
    };

    AudioManager();
    ~AudioManager();

    bool initialize();
    bool initialize(const Config& config);
    void shutdown();

    bool is_initialized() const;

    bool load_music(const std::string& path);
    bool load_sound(const std::string& path);

    bool play_music(const std::string& path, int loops = -1);
    bool play_sound(const std::string& path, int loops = 0);

    void pause_music();
    void resume_music();
    void stop_music();

    bool is_music_playing() const;
    bool is_music_paused() const;

    void set_master_volume(float volume);
    void set_music_volume(float volume);
    void set_sound_volume(float volume);

    float get_master_volume() const;
    float get_music_volume() const;
    float get_sound_volume() const;

    void unload_music(const std::string& path);
    void unload_sound(const std::string& path);

    void clear();

    unsigned int get_music_count() const;
    unsigned int get_sound_count() const;

private:
    std::string normalize_path(const std::string& path) const;
    int calculate_volume(float volume) const;
    void update_volumes();

    Config m_config;

    std::unordered_map<std::string, Mix_Music*> m_music;
    std::unordered_map<std::string, Mix_Chunk*> m_sounds;

    float m_master_volume;
    float m_music_volume;
    float m_sound_volume;

    bool m_initialized;
    bool m_audio_subsystem_owned;
};

}
