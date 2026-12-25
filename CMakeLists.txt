cmake_minimum_required(VERSION 3.22)

project(Trackloom VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_gui_app(Trackloom
    PRODUCT_NAME "Trackloom"
    COMPANY_NAME "Trackloom"
    BUNDLE_ID "org.trackloom.app"
)

target_sources(Trackloom PRIVATE
    src/Main.cpp
)

juce_generate_juce_header(Trackloom)

target_compile_definitions(Trackloom PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
)

target_link_libraries(Trackloom PRIVATE
    juce::juce_audio_utils
    juce::juce_gui_extra
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
