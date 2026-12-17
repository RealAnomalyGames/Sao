#include <sao/audio/audio_manager.hpp>

#include <SDL.h>

#include <algorithm>
#include <filesystem>

namespace sao {

AudioManager::AudioManager()
    : m_master_volume(1.0f),
      m_music_volume(1.0f),
      m_sound_volume(1.0f),
      m_initialized(false),
      m_audio_subsystem_owned(false) {
}

AudioManager::~AudioManager() {
    shutdown();
}

bool AudioManager::initialize(const Config& config) {
    if (m_initialized) {
        return false;
    }

    m_config = config;

    if ((SDL_WasInit(SDL_INIT_AUDIO) & SDL_INIT_AUDIO) == 0) {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
            return false;
        }

        m_audio_subsystem_owned = true;
    }

    const int requested_codecs = MIX_INIT_MP3 | MIX_INIT_OGG;
    const int initialized_codecs = Mix_Init(requested_codecs);

    if ((initialized_codecs & requested_codecs) != requested_codecs) {
        Mix_Quit();

        if (m_audio_subsystem_owned) {
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
            m_audio_subsystem_owned = false;
        }

        return false;
    }

    if (Mix_OpenAudio(
        m_config.frequency,
        m_config.format,
        m_config.channels,
        m_config.chunk_size
    ) != 0) {
        Mix_Quit();

        if (m_audio_subsystem_owned) {
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
            m_audio_subsystem_owned = false;
        }

        return false;
    }

    m_initialized = true;

    Mix_AllocateChannels(32);
    update_volumes();

    return true;
}

void AudioManager::shutdown() {
    if (!m_initialized) {
        return;
    }

    Mix_HaltMusic();
    Mix_HaltChannel(-1);

    clear();

    Mix_CloseAudio();
    Mix_Quit();

    if (m_audio_subsystem_owned) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        m_audio_subsystem_owned = false;
    }

    m_initialized = false;
}

bool AudioManager::is_initialized() const {
    return m_initialized;
}

std::string AudioManager::normalize_path(const std::string& path) const {
    return std::filesystem::absolute(path).lexically_normal().string();
}

bool AudioManager::load_music(const std::string& path) {
    if (!m_initialized || path.empty()) {
        return false;
    }

    const std::string key = normalize_path(path);

    if (m_music.find(key) != m_music.end()) {
        return true;
    }

    Mix_Music* music = Mix_LoadMUS(key.c_str());

    if (!music) {
        return false;
    }

    m_music.emplace(key, music);
    return true;
}

bool AudioManager::load_sound(const std::string& path) {
    if (!m_initialized || path.empty()) {
        return false;
    }

    const std::string key = normalize_path(path);

    if (m_sounds.find(key) != m_sounds.end()) {
        return true;
    }

    Mix_Chunk* sound = Mix_LoadWAV(key.c_str());

    if (!sound) {
        return false;
    }

    m_sounds.emplace(key, sound);
    return true;
}

bool AudioManager::play_music(const std::string& path, int loops) {
    if (!m_initialized || loops < -1) {
        return false;
    }

    if (!load_music(path)) {
        return false;
    }

    const std::string key = normalize_path(path);
    Mix_Music* music = m_music.at(key);

    return Mix_PlayMusic(music, loops) == 0;
}

bool AudioManager::play_sound(const std::string& path, int loops) {
    if (!m_initialized || loops < 0) {
        return -1;
    }

    if (!load_sound(path)) {
        return -1;
    }

    const std::string key = normalize_path(path);
    Mix_Chunk* sound = m_sounds.at(key);

    const int channel = Mix_PlayChannel(-1, sound, loops);

    if (channel >= 0) {
        Mix_Volume(
            channel,
            calculate_volume(m_master_volume * m_sound_volume)
        );
    }

    return channel;
}

void AudioManager::pause_music() {
    if (m_initialized) {
        Mix_PauseMusic();
    }
}

void AudioManager::resume_music() {
    if (m_initialized) {
        Mix_ResumeMusic();
    }
}

void AudioManager::stop_music() {
    if (m_initialized) {
        Mix_HaltMusic();
    }
}

bool AudioManager::is_music_playing() const {
    return m_initialized && Mix_PlayingMusic() != 0;
}

bool AudioManager::is_music_paused() const {
    return m_initialized && Mix_PausedMusic() != 0;
}

int AudioManager::calculate_volume(float volume) const {
    volume = std::clamp(volume, 0.0f, 1.0f);
    return static_cast<int>(volume * MIX_MAX_VOLUME);
}

void AudioManager::update_volumes() {
    if (!m_initialized) {
        return;
    }

    Mix_VolumeMusic(
        calculate_volume(m_master_volume * m_music_volume)
    );

    Mix_Volume(
        -1,
        calculate_volume(m_master_volume * m_sound_volume)
    );
}

void AudioManager::set_master_volume(float volume) {
    m_master_volume = std::clamp(volume, 0.0f, 1.0f);
    update_volumes();
}

void AudioManager::set_music_volume(float volume) {
    m_music_volume = std::clamp(volume, 0.0f, 1.0f);
    update_volumes();
}

void AudioManager::set_sound_volume(float volume) {
    m_sound_volume = std::clamp(volume, 0.0f, 1.0f);
    update_volumes();
}

float AudioManager::get_master_volume() const {
    return m_master_volume;
}

float AudioManager::get_music_volume() const {
    return m_music_volume;
}

float AudioManager::get_sound_volume() const {
    return m_sound_volume;
}

void AudioManager::unload_music(const std::string& path) {
    const std::string key = normalize_path(path);
    const auto it = m_music.find(key);

    if (it == m_music.end()) {
        return;
    }

    if (Mix_GetMusicType(it->second) != MUS_NONE &&
        Mix_PlayingMusic() &&
        Mix_GetMusicType(nullptr) != MUS_NONE) {
        Mix_HaltMusic();
    }

    Mix_FreeMusic(it->second);
    m_music.erase(it);
}

void AudioManager::unload_sound(const std::string& path) {
    const std::string key = normalize_path(path);
    const auto it = m_sounds.find(key);

    if (it == m_sounds.end()) {
        return;
    }

    Mix_HaltChannel(-1);
    Mix_FreeChunk(it->second);
    m_sounds.erase(it);
}

void AudioManager::clear() {
    if (m_initialized) {
        Mix_HaltMusic();
        Mix_HaltChannel(-1);
    }

    for (auto& entry : m_music) {
        Mix_FreeMusic(entry.second);
    }

    for (auto& entry : m_sounds) {
        Mix_FreeChunk(entry.second);
    }

    m_music.clear();
    m_sounds.clear();
}

unsigned int AudioManager::get_music_count() const {
    return static_cast<unsigned int>(m_music.size());
}

unsigned int AudioManager::get_sound_count() const {
    return static_cast<unsigned int>(m_sounds.size());
}

}
