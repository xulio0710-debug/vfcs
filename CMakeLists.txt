cmake_minimum_required(VERSION 3.22)
project(VFCS VERSION 1.0.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Usa -DJUCE_DIR_LOCAL=ruta para una copia local; si no, se descarga JUCE 8.0.4
if(JUCE_DIR_LOCAL)
    add_subdirectory(${JUCE_DIR_LOCAL} juce)
else()
    include(FetchContent)
    FetchContent_Declare(juce GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
                         GIT_TAG 8.0.4 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(juce)
endif()

juce_add_plugin(VFCS
    COMPANY_NAME "Prod Gebe"
    PRODUCT_NAME "VFCS"
    PLUGIN_MANUFACTURER_CODE Pgbe
    PLUGIN_CODE Vfcs
    FORMATS VST3
    VST3_CATEGORIES Fx)

target_sources(VFCS PRIVATE
    Source/PluginProcessor.cpp Source/PluginEditor.cpp
    Source/Parameters/ParameterLayout.cpp
    Source/GUI/VFCSLookAndFeel.cpp Source/GUI/VFCSComponents.cpp)

target_compile_definitions(VFCS PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(VFCS
    PRIVATE juce::juce_audio_utils
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)

add_executable(VFCSTests Tests/HostTests.cpp)
target_include_directories(VFCSTests PRIVATE Source $<TARGET_PROPERTY:VFCS,INCLUDE_DIRECTORIES>)
target_compile_definitions(VFCSTests PRIVATE $<TARGET_PROPERTY:VFCS,COMPILE_DEFINITIONS>)
target_link_libraries(VFCSTests PRIVATE VFCS)
