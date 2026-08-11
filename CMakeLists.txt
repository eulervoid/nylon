cmake_minimum_required(VERSION 3.22)

project(Nylon VERSION 1.3.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_subdirectory(Libraries/JUCE)

# Icons kept under Resources/Icons/ but not listed here stay in the repo only.
set(NYLON_ICONS
    Resources/Icons/adsr.svg
    Resources/Icons/amp.svg
    Resources/Icons/circle.svg
    Resources/Icons/deselected.svg
    Resources/Icons/distort.svg
    Resources/Icons/favourite.svg
    Resources/Icons/glide.svg
    Resources/Icons/harddrive.svg
    Resources/Icons/hipass.svg
    Resources/Icons/left.svg
    Resources/Icons/lfo.svg
    Resources/Icons/lift.svg
    Resources/Icons/link.svg
    Resources/Icons/logo.svg
    Resources/Icons/lopass.svg
    Resources/Icons/minus.svg
    Resources/Icons/plus.svg
    Resources/Icons/power.svg
    Resources/Icons/preferences.svg
    Resources/Icons/press.svg
    Resources/Icons/redo.svg
    Resources/Icons/resave.svg
    Resources/Icons/reset.svg
    Resources/Icons/retrigger.svg
    Resources/Icons/right.svg
    Resources/Icons/save.svg
    Resources/Icons/saw.svg
    Resources/Icons/sawInv.svg
    Resources/Icons/selected.svg
    Resources/Icons/sine.svg
    Resources/Icons/slide.svg
    Resources/Icons/square.svg
    Resources/Icons/strike.svg
    Resources/Icons/sync.svg
    Resources/Icons/undo.svg
    Resources/Icons/x.svg)

file(GLOB NYLON_FONTS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Layout/*.otf")

juce_add_binary_data(NylonData
    HEADER_NAME BinaryData.h
    NAMESPACE BinaryData
    SOURCES
        Resources/Default.preset
        Resources/Layout/Layout.json
        ${NYLON_FONTS}
        ${NYLON_ICONS})

juce_add_plugin(Nylon
    COMPANY_NAME "Wave Casual"
    BUNDLE_ID com.wavecasual.nylon
    PLUGIN_MANUFACTURER_CODE WCAS
    PLUGIN_CODE n120
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "Nylon"
    PLUGIN_NAME "Nylon"
    DESCRIPTION "synth"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    VST3_CATEGORIES Instrument Synth
    AU_MAIN_TYPE kAudioUnitType_MusicDevice
    NEEDS_WEB_BROWSER FALSE
    NEEDS_CURL FALSE)

juce_generate_juce_header(Nylon)

target_sources(Nylon
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/Modules/wcas_core/Utility/UtilityFunctions.cpp
        Source/Modules/wcas_state/State/Actions.cpp
        Source/Modules/wcas_state/State/UiStateManager.cpp
        Source/Modules/wcas_audio/Audio/FaustParameterConnector.cpp
        Source/Modules/wcas_audio/wcas_audio.cpp
        Source/Modules/wcas_layout/LookAndFeel/LookAndFeel.cpp)

target_include_directories(Nylon
    PRIVATE
        Source
        Source/Modules
        Source/Modules/wcas_core
        Source/Modules/wcas_state
        Source/Modules/wcas_audio
        Source/Modules/wcas_layout)

target_compile_definitions(Nylon
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_REPORT_APP_USAGE=0
        $<$<CONFIG:Debug>:JUCE_DISABLE_CAUTIOUS_PARAMETER_ID_CHECKING=1>)

target_link_libraries(Nylon
    PRIVATE
        NylonData
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags)

if(MSVC)
    target_compile_options(Nylon PRIVATE
        /wd4100 /wd4458 /wd4244 /wd4065 /wd4804 /wd4018 /wd4267 /wd4189)
endif()
