
cmake_minimum_required(VERSION 3.22)

project(ToneForge VERSION 0.1.0)

add_subdirectory(../JUCE JUCE)

juce_add_gui_app(ToneForge
    PRODUCT_NAME "ToneForge"
)

target_sources(ToneForge PRIVATE
    src/Main.cpp
)

target_compile_features(ToneForge PRIVATE cxx_std_17)

target_compile_definitions(ToneForge PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
)

target_link_libraries(ToneForge PRIVATE
    juce::juce_audio_utils
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags
)
