include_directories(${CMAKE_SOURCE_DIR}/src)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(glfwExample
    glfwExample.cpp
    Window.cpp
    GLSL.cpp
    SceneParser_JSON.cpp
    Sphere.cpp
    ../src/model_obj.cpp
    PerspectiveCamera.cpp
    SceneRenderer.cpp
)

target_link_libraries(glfwExample PRIVATE glm::glm nlohmann_json::nlohmann_json)
target_link_libraries (glfwExample PRIVATE GLEW::GLEW)
target_link_libraries (glfwExample PRIVATE glfw)

if(APPLE)
    target_link_libraries(glfwExample PRIVATE
        "-framework OpenGL"
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
    )
else()
    target_link_libraries(glfwExample PRIVATE OpenGL::GL)
endif()

target_link_libraries (glfwExample PRIVATE PNG::PNG)
target_link_libraries (glfwExample PRIVATE ZLIB::ZLIB)

