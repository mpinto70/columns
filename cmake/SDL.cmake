include(FetchContent)

find_package(SDL3 3.2.6 QUIET CONFIG COMPONENTS SDL3-shared)
if(SDL3_FOUND)
    find_package(SDL3_ttf 3.2 QUIET CONFIG)
else()
    FetchContent_Declare(
        SDL3
        URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-3.4.22.tar.gz
        URL_HASH SHA256=60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427
        EXCLUDE_FROM_ALL
    )
    block(SCOPE_FOR VARIABLES)
        set(SDL_AUDIO OFF)
        if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
            # SDL treats missing X11 extensions as fatal even though basic windowing works without them.
            foreach(extension XCURSOR XDBE XINPUT XFIXES XRANDR XSCRNSAVER XSHAPE XSYNC XTEST)
                set(SDL_X11_${extension} OFF)
            endforeach()
        endif()
        FetchContent_MakeAvailable(SDL3)
    endblock()
endif()

if(NOT TARGET SDL3_ttf::SDL3_ttf)
    FetchContent_Declare(
        SDL3_ttf
        URL https://github.com/libsdl-org/SDL_ttf/releases/download/release-3.2.2/SDL3_ttf-3.2.2.tar.gz
        URL_HASH SHA256=63547d58d0185c833213885b635a2c0548201cc8f301e6587c0be1a67e1e045d
        EXCLUDE_FROM_ALL
    )
    block(SCOPE_FOR VARIABLES)
        if(NOT DEFINED BUILD_SHARED_LIBS)
            set(BUILD_SHARED_LIBS OFF)
        endif()
        if(NOT DEFINED CMAKE_POSITION_INDEPENDENT_CODE)
            set(CMAKE_POSITION_INDEPENDENT_CODE ON)
        endif()
        FetchContent_MakeAvailable(SDL3_ttf)
    endblock()
endif()
