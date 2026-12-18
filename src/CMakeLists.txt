qt_add_executable(samegame main.cpp)

qt_add_resources(samegame "app_resources"
    PREFIX "/"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}"
    FILES
        contents/ui/samegame.qml
        contents/ui/BoomBlock.qml
        contents/ui/Dialog.qml
        contents/ui/samegame.js
        contents/ui/shared/pics/background.jpg
        contents/ui/shared/pics/blueStar.png
        contents/ui/shared/pics/blueStone.svg
        contents/ui/shared/pics/greenStar.png
        contents/ui/shared/pics/greenStone.svg
        contents/ui/shared/pics/redStar.png
        contents/ui/shared/pics/redStone.svg
        contents/ui/shared/pics/star.png
        contents/ui/shared/pics/yellowStone.png)

target_link_libraries(samegame PRIVATE
    Qt::Core
    Qt::Gui
    Qt::Qml
    Qt::Quick
    Qt::QuickControls2
    Qt::Svg
    Qt::Sql
    Qt::Multimedia)

set(SAMEGAME_SOUNDS bgm pop click shake clear failure)

if(NOT EMSCRIPTEN)
    list(TRANSFORM SAMEGAME_SOUNDS PREPEND "contents/ui/sounds/" OUTPUT_VARIABLE _sounds)
    list(TRANSFORM _sounds APPEND ".ogg")
    qt_add_resources(samegame "sounds"
        PREFIX "/"
        BASE "${CMAKE_CURRENT_SOURCE_DIR}"
        FILES ${_sounds})
else()
    # Qt's wasm media player plays sounds through an HTML <audio> element and
    # labels .ogg as audio/vorbis, a type browsers refuse, so the web build
    # embeds MP3 copies (audio/mpeg) instead. See soundBase in main.cpp.
    find_program(FFMPEG_EXECUTABLE ffmpeg REQUIRED)
    set(_web_sound_dir "${CMAKE_CURRENT_BINARY_DIR}/web-sounds")
    file(MAKE_DIRECTORY "${_web_sound_dir}")
    set(_sounds)
    foreach(_name IN LISTS SAMEGAME_SOUNDS)
        set(_in  "${CMAKE_CURRENT_SOURCE_DIR}/contents/ui/sounds/${_name}.ogg")
        set(_out "${_web_sound_dir}/${_name}.mp3")
        if(NOT EXISTS "${_out}" OR "${_in}" IS_NEWER_THAN "${_out}")
            execute_process(
                COMMAND "${FFMPEG_EXECUTABLE}" -nostdin -loglevel error -y
                        -i "${_in}" -codec:a libmp3lame -q:a 4 "${_out}"
                RESULT_VARIABLE _rc)
            if(NOT _rc EQUAL 0)
                message(FATAL_ERROR "ffmpeg failed to convert ${_in}")
            endif()
        endif()
        list(APPEND _sounds "${_out}")
    endforeach()
    qt_add_resources(samegame "web_sounds"
        PREFIX "/web-sounds"
        BASE "${_web_sound_dir}"
        FILES ${_sounds})

    # Replace Qt's default wasm_shell.html with our own page shell.
    configure_file(${PROJECT_SOURCE_DIR}/wasm/index.html
                   ${CMAKE_CURRENT_BINARY_DIR}/index.html COPYONLY)
endif()

include(GNUInstallDirs)
install(TARGETS samegame
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    BUNDLE  DESTINATION .)
