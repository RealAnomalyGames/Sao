#pragma once

namespace sao {

class GameObject;

class Component {
public:
    Component();
    virtual ~Component();

    void initialize();
    void update(float delta_time);
    void destroy();

    void set_enabled(bool enabled);
    bool is_enabled() const;
    bool is_initialized() const;

    GameObject* get_game_object() const;

protected:
    virtual bool on_initialize();
    virtual void on_update(float delta_time);
    virtual void on_destroy();

private:
    friend class GameObject;

    GameObject* m_game_object;
    bool m_enabled;
    bool m_initialized;
};

}
