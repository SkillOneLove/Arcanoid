add_executable(Arcanoid
    "Arcanoid.cpp"
    "Game.cpp"
    "Ball.cpp"
    "Paddle.cpp"
    "Block.cpp"
    "Bonus.cpp"
    "Collision.cpp"

    "Arcanoid.h"
    "Game.h"
    "Ball.h"
    "Paddle.h"
    "Block.h"
    "Bonus.h"
    "Collision.h"
    "Constants.h"
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Arcanoid PROPERTY CXX_STANDARD 20)
endif()

target_link_libraries(Arcanoid PRIVATE sfml-graphics sfml-window sfml-system)

# Для Windows: копирование DLL SFML рядом с exe при сборке из исходников SFML.
if (WIN32 AND TARGET sfml-graphics)
  add_custom_command(TARGET Arcanoid POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      $<TARGET_FILE:sfml-graphics>
      $<TARGET_FILE:sfml-window>
      $<TARGET_FILE:sfml-system>
      $<TARGET_FILE_DIR:Arcanoid>
  )
endif()
