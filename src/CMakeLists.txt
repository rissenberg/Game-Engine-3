set(TARGET_NAME main)
set(SOURCES main.cpp
        Sample/Systems/MovementSystem.cpp
        Sample/Systems/MovementSystem.h
        Sample/Systems/InitSystem.cpp
        Sample/Systems/InitSystem.h
        Sample/Components/PositionComponent.h
        Sample/Components/MovementComponent.h
        Sample/Systems/InputSystem.cpp
        Sample/Systems/InputSystem.h
        Sample/Components/MoveInputEvent.h
        GameEngine/Input/InputManager.cpp
        GameEngine/Input/InputManager.h
        GameEngine/Input/InputAction.cpp
        GameEngine/Input/InputAction.h
        GameEngine/GameEngine.cpp
        GameEngine/GameEngine.h
        GameEngine/GameEngineConfiguration.h
        GameEngine/PathUtils.h
        GameEngine/Scene.cpp
        GameEngine/Scene.h
        GameEngine/Assets/AssetManager.cpp
        GameEngine/Assets/AssetManager.h
        GameEngine/Assets/Animation.cpp
        GameEngine/Assets/Animation.h
        Game/AssetNames.h
        Game/Components.h
        Game/Scenes/Menu/MenuScene.cpp
        Game/Scenes/Menu/MenuScene.h
        Game/Scenes/Game/GameScene.cpp
        Game/Scenes/Game/GameScene.h
        Game/Scenes/Game/GameSceneLoad.cpp
        Game/Scenes/Game/GameSceneCreate.cpp
        Game/Scenes/Game/GameSceneUpdate.cpp
        Sample/Components/GameSystemsContext.h
        Sample/Components/RenderMode.h
        Sample/Utils/GameWorldUtils.cpp
        Sample/Utils/GameWorldUtils.h
        Sample/Utils/RenderUtils.cpp
        Sample/Utils/RenderUtils.h
        Sample/Systems/PlayerInputSystem.cpp
        Sample/Systems/PlayerInputSystem.h
        Sample/Systems/PhysicsSystem.cpp
        Sample/Systems/PhysicsSystem.h
        Sample/Systems/BulletSystem.cpp
        Sample/Systems/BulletSystem.h
        Sample/Systems/AnimationSystem.cpp
        Sample/Systems/AnimationSystem.h
        Sample/Systems/CameraSystem.cpp
        Sample/Systems/CameraSystem.h
        Sample/Systems/RenderSystem.cpp
        Sample/Systems/RenderSystem.h
)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/Assets
        DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
configure_file(assets.json ${CMAKE_CURRENT_BINARY_DIR}/assets.json COPYONLY)
configure_file(game_config.json ${CMAKE_CURRENT_BINARY_DIR}/game_config.json COPYONLY)
configure_file(level.json ${CMAKE_CURRENT_BINARY_DIR}/level.json COPYONLY)
if (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/Shaders)
        file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/Shaders
                DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endif()

add_subdirectory(Ecs)

add_executable(${TARGET_NAME}
        ${SOURCES})

#target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_compile_features(${TARGET_NAME} PRIVATE cxx_std_20)

target_link_libraries(${TARGET_NAME} PUBLIC ${ECS_LIB_NAME})
target_link_libraries(${TARGET_NAME} PUBLIC ImGui-SFML::ImGui-SFML)
target_link_libraries(${TARGET_NAME} PRIVATE nlohmann_json::nlohmann_json)
