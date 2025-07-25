project(ppt LANGUAGES CXX)

add_compile_options("/utf-8")

SET(src_dir ${CMAKE_CURRENT_SOURCE_DIR})

# ${CMAKE_CURRENT_SOURCE_DIR} #当前cmakelists文件位置
# ${CMAKE_SOURCE_DIR}         #顶层cmakelists文件
# ${PROJECT_SOURCE_DIR}       #顶层cmakelists文件

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets  AxContainer )

set(SDK_DIR "" CACHE PATH  "Directory of SDK")

file(GLOB PROJ_SRCS "*.cpp")
file(GLOB PROJ_HEADERS "*.h")

set(sources ${PROJ_SRCS})
set(headers ${PROJ_HEADERS})

set(CMAKE_AUTOMOC ON)  # 对应QT5_WRAP_CPP()      /QT4_WRAP_CPP()
set(CMAKE_AUTORCC ON)  # 对应QT5_ADD_RESOURCES() /QT4_ADD_RESOURCES()
set(CMAKE_AUTOUIC ON)  # 对应QT5_WRAP_UI()       / QT5_WRAP_UI()

SET(Qt_UI_FILES
ppt.ui
)

SET(QtTime_SRCS
    ${headers}
    ${sources}
)

SET(Qt_Resources 
ppt.qrc
)



SET(INCLUDE_DIR
    #${fmt_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}
    ${src_dir}
    ${SDK_DIR}/spdlog/include
)

SET(LINK_DIR
"D:/Qt2/Qt5.12.1/5.12.1/msvc2015_64/lib"
)

set(QtTime_LIBS
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::AxContainer
    qtmain
)

add_executable(${PROJECT_NAME} ${QtTime_SRCS} ) # ${Qt_UI_FILES} ${Qt_Resources}
target_link_directories(${PROJECT_NAME} PUBLIC ${LINK_DIR})
target_include_directories(${PROJECT_NAME} PUBLIC ${INCLUDE_DIR})
target_link_libraries(${PROJECT_NAME} ${QtTime_LIBS})
set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "GenPPT")

if (WIN32)
    target_link_options(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:Debug>:/SUBSYSTEM:CONSOLE>
        $<$<CONFIG:Release>:/SUBSYSTEM:WINDOWS>
    )
endif()
