cmake_minimum_required(VERSION 3.16)
project(RestaurantSimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ─── Find dependencies ────────────────────────────────────────────────
find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(Threads REQUIRED)

# ─── ImGui sources ────────────────────────────────────────────────────
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/external/imgui)
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

# ─── Application sources ─────────────────────────────────────────────
set(MODEL_SOURCES
    src/model/Menu.cpp
    src/model/Order.cpp
    src/model/Customer.cpp
    src/model/Kitchen.cpp
    src/model/Scheduler.cpp
)

set(CONTROLLER_SOURCES
    src/controller/SimulationController.cpp
    src/controller/CustomerController.cpp
    src/controller/KitchenController.cpp
    src/controller/SchedulerController.cpp
)

set(VIEW_SOURCES
    src/view/MainView.cpp
    src/view/RestaurantView.cpp
    src/view/OrderQueueView.cpp
    src/view/CustomerStatusView.cpp
    src/view/SchedulingView.cpp
    src/view/StatisticsView.cpp
    src/view/LogView.cpp
)

# ─── Static library for model+controller (reusable by tests) ─────────
add_library(restaurant_core STATIC
    ${MODEL_SOURCES}
    ${CONTROLLER_SOURCES}
)
target_include_directories(restaurant_core PUBLIC
    ${CMAKE_SOURCE_DIR}/src
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)
target_link_libraries(restaurant_core PUBLIC
    Threads::Threads
)

# ─── Main executable ─────────────────────────────────────────────────
add_executable(restaurant_sim
    src/main.cpp
    ${VIEW_SOURCES}
    ${IMGUI_SOURCES}
)
target_include_directories(restaurant_sim PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)
target_link_libraries(restaurant_sim PRIVATE
    restaurant_core
    glfw
    OpenGL::GL
    ${CMAKE_DL_LIBS}
    Threads::Threads
)

# ─── Tests ────────────────────────────────────────────────────────────
enable_testing()

add_executable(restaurant_tests
    tests/test_scheduler.cpp
    tests/test_synchronization.cpp
    tests/test_integration.cpp
    tests/test_main.cpp
)
target_include_directories(restaurant_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)
target_link_libraries(restaurant_tests PRIVATE
    restaurant_core
    Threads::Threads
)
add_test(NAME RestaurantTests COMMAND restaurant_tests)
