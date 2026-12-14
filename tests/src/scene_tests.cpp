#include <sao/scene/scene_manager.hpp>

extern void test_result(const char* name, bool result);

class TestComponent : public sao::Component {
public:
    int updates = 0;
    bool initialized = false;
    bool destroyed = false;

protected:
    bool on_initialize() override {
        initialized = true;
        return true;
    }

    void on_update(float) override {
        ++updates;
    }

    void on_destroy() override {
        destroyed = true;
    }
};

void run_scene_tests() {
    sao::SceneManager manager;

    test_result(
        "Scene manager starts empty",
        manager.get_scene_count() == 0
    );

    sao::Scene* scene = manager.create_scene("Main Scene");

    test_result(
        "Scene creation succeeds",
        scene != nullptr
    );

    test_result(
        "Scene manager counts scenes",
        manager.get_scene_count() == 1
    );

    test_result(
        "Duplicate scene names are rejected",
        manager.create_scene("Main Scene") == nullptr
    );

    sao::GameObject* player = scene->create_object("Player");

    test_result(
        "Scene creates game objects",
        player != nullptr
    );

    sao::GameObject* weapon = player->create_child("Weapon");

    test_result(
        "GameObject creates child objects",
        weapon != nullptr && weapon->get_parent() == player
    );

    test_result(
        "Scene finds child objects by name",
        scene->find_object("Weapon") == weapon
    );

    test_result(
        "Scene finds objects by ID",
        scene->find_object(player->get_id()) == player
    );

    player->get_transform().set_position(100.0f, 50.0f);
    weapon->get_transform().set_position(10.0f, 5.0f);

    sao::WorldTransform world = weapon->get_world_transform();

    test_result(
        "Child inherits parent position",
        world.x == 110.0f && world.y == 55.0f
    );

    player->get_transform().rotation = 90.0f;

    world = weapon->get_world_transform();

    test_result(
        "Child inherits parent rotation",
        world.rotation == 90.0f
    );

    player->get_transform().rotation = 0.0f;

    auto* component = player->add_component<TestComponent>();

    test_result(
        "GameObject adds components",
        component != nullptr
    );

    test_result(
        "Component can be retrieved",
        player->get_component<TestComponent>() == component
    );

    test_result(
        "Component starts uninitialized",
        !component->is_initialized()
    );

    test_result(
        "Scene switches successfully",
        manager.set_active_scene("Main Scene")
    );

    test_result(
        "Active scene is correct",
        manager.get_active_scene() == scene
    );

    test_result(
        "Scene initializes its objects",
        component->initialized && component->is_initialized()
    );

    manager.update(1.0f / 60.0f);

    test_result(
        "Scene updates its components",
        component->updates == 1
    );

    player->set_active(false);
    manager.update(1.0f / 60.0f);

    test_result(
        "Inactive objects do not update",
        component->updates == 1
    );

    player->set_active(true);

    component->set_enabled(false);
    manager.update(1.0f / 60.0f);

    test_result(
        "Disabled components do not update",
        component->updates == 1
    );

    component->set_enabled(true);
    manager.update(1.0f / 60.0f);

    test_result(
        "Enabled components update again",
        component->updates == 2
    );

    test_result(
        "Scene removal succeeds",
        manager.remove_scene("Main Scene")
    );

    test_result(
        "Active scene clears after removal",
        manager.get_active_scene() == nullptr
    );

    test_result(
        "Scene manager becomes empty",
        manager.get_scene_count() == 0
    );
}
