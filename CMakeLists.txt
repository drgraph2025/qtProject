# https://blog.csdn.net/qq_73316513/article/details/144341569 QT6的opencv4.10环境配置
cmake_minimum_required(VERSION 3.5)

set(DRUI_VERSION 0.4.4.0)

project(DrGraph VERSION ${DRUI_VERSION} LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../output/bin)

# 启用并行编译
include(ProcessorCount)
ProcessorCount(N)
if(NOT N EQUAL 0)
    set(CMAKE_BUILD_PARALLEL_LEVEL ${N})
    message(STATUS "并行编译: 使用 ${N} 个线程")
endif()

# 构建目录优化 - 减少I/O操作
# set(CMAKE_OBJECT_PATH_MAX 100)
# 添加预编译头文件支持
# target_precompile_headers(${PROJECT_NAME} PRIVATE cpp/stable.h)

# 禁用自动生成的MOC文件缓存
# set_target_properties(${PROJECT_NAME} PROPERTIES AUTOMOC_MOC_OPTIONS "-M")

# GCC/Clang编译器优化
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pipe -Wall -Wextra")
# set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -flto")

find_package(Qt6 6.5 COMPONENTS Quick ShaderTools REQUIRED)
qt_standard_project_setup(REQUIRES 6.5)
# 添加这一行来处理 Qt 策略警告
qt_policy(SET QTP0004 NEW)
# find_package(Qt6 6.5 COMPONENTS Quick REQUIRED)


function(hus_add_win_rc _target)
    if(NOT WIN32)
        return()
    endif()

    set(options)
    set(oneValueArgs COMMENTS NAME VERSION COMPANY DESCRIPTION COPYRIGHT TRADEMARK OUTPUT_FILE)
    set(multiValueArgs ICONS)
    cmake_parse_arguments(PARAM "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    set(_comments ${PARAM_COMMENTS})
    set(_name ${PARAM_NAME})
    set(_version ${PARAM_VERSION})
    set(_company ${PARAM_COMPANY})
    set(_desc ${PARAM_DESCRIPTION})
    set(_copyright ${PARAM_COPYRIGHT})
    set(_trademark ${PARAM_TRADEMARK})
    set(_out_file ${PARAM_OUTPUT_FILE})

    #Parse version string
    string(REPLACE "." ";" _version_list ${_version})
    list(LENGTH _version_list _version_count)
    list(PREPEND _version_list 0) # Add placeholder
    foreach(_i RANGE 1 4)
        if(_i LESS_EQUAL _version_count)
            list(GET _version_list ${_i} _item)
        else()
            set(_item 0)
        endif()

        set(_ver_${_i} ${_item})
    endforeach()
    set(RC_VERSION ${_ver_1},${_ver_2},${_ver_3},${_ver_4})
    set(RC_VERSION_STRING ${_ver_1}.${_ver_2}.${_ver_3}.${_ver_4})

    #Parse file type
    GET_FILENAME_COMPONENT(_file_ext ${_name} EXT)
    if (_file_ext STREQUAL ".exe")
        set(RC_FILE_TYPE VFT_APP)
    elseif (_file_ext STREQUAL ".dll")
        set(RC_FILE_TYPE VFT_DLL)
    elseif (_file_ext STREQUAL ".lib")
        set(RC_FILE_TYPE VFT_STATIC_LIB)
    else()
        set(RC_FILE_TYPE VFT_UNKNOWN)
    endif()

    set(RC_COMMENTS ${_comments})
    set(RC_COMPANY ${_company})
    set(RC_DESCRIPTION ${_desc})
    set(RC_COPYRIGHT ${_copyright})
    set(RC_TRADEMARK ${_trademark})
    set(RC_FILENAME ${_name})
    set(RC_PROJECT_NAME ${_target})

    set(_icons)

    if(PARAM_ICONS)
        set(_index 1)

        foreach(_icon IN LISTS PARAM_ICONS)
            get_filename_component(_icon_path ${_icon} ABSOLUTE)
            string(APPEND _icons "IDI_ICON${_index}    ICON    \"${_icon_path}\"\n")
            math(EXPR _index "${_index} +1")
        endforeach()
    endif()

    set(RC_ICONS ${_icons})

    # 生成实际的rc文件内容
    file(WRITE ${_out_file} "#include <winres.h>\n\n")
    file(APPEND ${_out_file} "VS_VERSION_INFO VERSIONINFO\n")
    file(APPEND ${_out_file} "FILEVERSION ${RC_VERSION}\n")
    file(APPEND ${_out_file} "PRODUCTVERSION ${RC_VERSION}\n")
    file(APPEND ${_out_file} "FILEFLAGSMASK 0x3fL\n")
    file(APPEND ${_out_file} "#ifdef _DEBUG\n")
    file(APPEND ${_out_file} "FILEFLAGS 0x1L\n")
    file(APPEND ${_out_file} "#else\n")
    file(APPEND ${_out_file} "FILEFLAGS 0x0L\n")
    file(APPEND ${_out_file} "#endif\n")
    file(APPEND ${_out_file} "FILEOS 0x40004L\n")
    file(APPEND ${_out_file} "FILETYPE 0x1L\n")
    file(APPEND ${_out_file} "FILESUBTYPE 0x0L\n")
    file(APPEND ${_out_file} "BEGIN\n")
    file(APPEND ${_out_file} "    BLOCK \"StringFileInfo\"\n")
    file(APPEND ${_out_file} "    BEGIN\n")
    file(APPEND ${_out_file} "        BLOCK \"040904b0\"\n")
    file(APPEND ${_out_file} "        BEGIN\n")
    file(APPEND ${_out_file} "            VALUE \"Comments\", \"${RC_COMMENTS}\"\n")
    file(APPEND ${_out_file} "            VALUE \"CompanyName\", \"${RC_COMPANY}\"\n")
    file(APPEND ${_out_file} "            VALUE \"FileDescription\", \"${RC_DESCRIPTION}\"\n")
    file(APPEND ${_out_file} "            VALUE \"FileVersion\", \"${RC_VERSION_STRING}\"\n")
    file(APPEND ${_out_file} "            VALUE \"InternalName\", \"${RC_PROJECT_NAME}\"\n")
    file(APPEND ${_out_file} "            VALUE \"LegalCopyright\", \"${RC_COPYRIGHT}\"\n")
    file(APPEND ${_out_file} "            VALUE \"LegalTrademarks\", \"${RC_TRADEMARK}\"\n")
    file(APPEND ${_out_file} "            VALUE \"OriginalFilename\", \"${RC_FILENAME}\"\n")
    file(APPEND ${_out_file} "            VALUE \"ProductName\", \"${RC_PROJECT_NAME}\"\n")
    file(APPEND ${_out_file} "            VALUE \"ProductVersion\", \"${RC_VERSION_STRING}\"\n")
    file(APPEND ${_out_file} "        END\n")
    file(APPEND ${_out_file} "    END\n")
    file(APPEND ${_out_file} "    BLOCK \"VarFileInfo\"\n")
    file(APPEND ${_out_file} "    BEGIN\n")
    file(APPEND ${_out_file} "        VALUE \"Translation\", 0x0409, 1200\n")
    file(APPEND ${_out_file} "    END\n")
    file(APPEND ${_out_file} "END\n\n")
    
    # 添加图标资源
    if(NOT "${RC_ICONS}" STREQUAL "")
        file(APPEND ${_out_file} "${RC_ICONS}")
    endif()
endfunction()

set(DRGRAPH_RC_FILE "")
if (WIN32)
    set(DRGRAPH_RC_FILE ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_Resource.rc)
    hus_add_win_rc(${PROJECT_NAME}
        COMMENTS "DrGraph 原理示教"
        NAME "${PROJECT_NAME}.exe"
        COMPANY "ChangZhou WenWu I&T CO., LTD"
        DESCRIPTION ""
        VERSION "${PROJECT_VERSION}"
        COPYRIGHT "Copyright (C) 2025 ChangZhou WenWu I&T CO., LTD. All rights reserved."
        OUTPUT_FILE "${DRGRAPH_RC_FILE}"
    )
endif()

qt_add_executable(${PROJECT_NAME})

# 定义是否启用 DRGRAPH_APP 功能 
option(DRGRAPH_APP "Enable DrGraph App features" ON)
if(DRGRAPH_APP)
    target_compile_definitions(${PROJECT_NAME} PRIVATE DRGRAPH_APP)
endif()

option(DRGRAPH_OPENCV "Enable DrGraph OpenCV features" ON)
if(DRGRAPH_OPENCV)
    target_compile_definitions(${PROJECT_NAME} PRIVATE DRGRAPH_OPENCV)
    #设置opencv 路径，搜索opencv依赖项。 OpenCV的链接部分移动到 qt_add_executable() 之后
    #“Found OpenCV Windows Pack but it has no binaries compatible with your configuration.
    set(OpenCV_DIR D:/Qt/opencv-4.10.0/build/install/)
    find_package( OpenCV 4.10.0 REQUIRED)

    #向环境中添加指定库的头文件和路径。
    #Opencv cmake的模块将这些数据保存在${OpenCV_INCLUDE_DIRS}、${OpenCV_LIBS}。这些数据在编译后的\opencv-build\install 文件夹中“OpenCVConfig.cmake”文件中有定义。
    include_directories(${OpenCV_INCLUDE_DIRS})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${OpenCV_LIBS})
endif()

option(DRGRAPH_WEBSOCKET "Enable DrGraph WebSocket features" ON)
if(DRGRAPH_WEBSOCKET)
    target_compile_definitions(${PROJECT_NAME} PRIVATE DRGRAPH_WEBSOCKET)
    # 添加 WebSocket 支持
    find_package(Qt6 6.5 COMPONENTS WebSockets REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::WebSockets)
endif()

qt_add_qml_module(${PROJECT_NAME}
    URI DrGraph
    VERSION 1.0
    OUTPUT_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    RESOURCE_PREFIX "/"

    QML_FILES
        qml/DrGraph.qml
        qml/Ribbon/utils.js
        qml/Ribbon/RibbonTab.qml
        qml/Ribbon/RibbonToolbar.qml
        qml/Ribbon/RibbonPopup.qml
        qml/Ribbon/RibbonGallery.qml
        qml/Ribbon/DynamicComponent.qml
        qml/Ribbon/DockPanel.qml
        qml/Ribbon/DockSite.qml
        qml/Ribbon/RibbonWindow.qml
        qml/Ribbon/Ribbon.qml
        qml/Ribbon/DrText.qml
        qml/Ribbon/DrTextInput.qml
        qml/Ribbon/DrIcon.qml
        qml/Ribbon/DrScrollBar.qml
        qml/Ribbon/InnerTextArrow.qml
        qml/Ribbon/DrButton.qml
        qml/Ribbon/DrTabView.qml
        qml/Ribbon/DrTreeView.qml
        qml/Ribbon/InnerBorder.qml
        qml/Ribbon/DrTextArea.qml
        qml/Ribbon/DrProgressBar.qml
        qml/Ribbon/DrComboBox.qml
        qml/Ribbon/DrDial.qml

    SOURCES
        $<$<BOOL:${WIN32}>:${DRGRAPH_RC_FILE}>
        cpp/themeswitchitem.h cpp/themeswitchitem.cpp
        cpp/DrGraphDefs.h
        cpp/DrLog.cpp cpp/DrLog.h
        cpp/DrTheme.cpp  cpp/DrTheme.h
        cpp/DrApp.cpp  cpp/DrApp.h
        cpp/main.cpp
        cpp/DrBackground.cpp cpp/DrBackground.h
        cpp/DrTree.cpp cpp/DrTree.h
        App/Cpp/PaintBox.cpp App/Cpp/PaintBox.h
        App/Cpp/Common/THelper.cpp App/Cpp/Common/THelper.h
        App/Cpp/Common/CbwXml.cpp App/Cpp/Common/CbwXml.h
        App/Cpp/Common/TTypeConvert.cpp App/Cpp/Common/TTypeConvert.h

        # 条件编译源文件
        $<$<BOOL:${DRGRAPH_APP}>:App/Cpp/MainForm.cpp>
        $<$<BOOL:${DRGRAPH_APP}>:App/Cpp/MainForm.h>
        $<$<BOOL:${DRGRAPH_APP}>:App/Cpp/BaseGraphForm.cpp>
        $<$<BOOL:${DRGRAPH_APP}>:App/Cpp/BaseGraphForm.h>
        $<$<BOOL:${DRGRAPH_WEBSOCKET}>:App/Cpp/WebSocket.cpp>
        $<$<BOOL:${DRGRAPH_WEBSOCKET}>:App/Cpp/WebSocket.h>
        $<$<BOOL:${DRGRAPH_APP}>:App/Cpp/CbwObjects/CbwObject.cpp>
        $<$<BOOL:${DRGRAPH_APP}>:App/Cpp/CbwObjects/CbwObject.h>
        $<$<BOOL:${DRGRAPH_APP}>:App/Cpp/CbwObjects/MetaUnit.cpp>
        $<$<BOOL:${DRGRAPH_APP}>:App/Cpp/CbwObjects/MetaUnit.h>
)

qt_add_resources(${PROJECT_NAME} "images"
    PREFIX "/DrGraph"
    FILES
        resources/font/DrUI-Icons.ttf
        resources/images/DrGraph.ico
)
qt_add_resources(${PROJECT_NAME} "theme"
    PREFIX "/DrGraph"
    FILES
        resources/theme/theme.json
        resources/theme/Index.json
        resources/theme/HusButton.json
        resources/theme/HusCaptionButton.json
        resources/theme/HusTour.json
        resources/theme/HusIconText.json
        resources/theme/HusCopyableText.json
        resources/theme/HusMenu.json
        resources/theme/HusDivider.json
        resources/theme/HusSwitch.json
        resources/theme/HusScrollBar.json
        resources/theme/HusSlider.json
        resources/theme/HusTabView.json
        resources/theme/HusToolTip.json
        resources/theme/HusSelect.json
        resources/theme/HusMultiSelect.json
        resources/theme/HusInput.json
        resources/theme/HusRate.json
        resources/theme/HusRadio.json
        resources/theme/HusCheckBox.json
        resources/theme/HusDrawer.json
        resources/theme/HusCollapse.json
        resources/theme/HusCard.json
        resources/theme/HusPagination.json
        resources/theme/HusPopup.json
        resources/theme/HusTimeline.json
        resources/theme/HusTag.json
        resources/theme/HusTableView.json
        resources/theme/HusMessage.json
        resources/theme/HusAutoComplete.json
        resources/theme/HusProgress.json
        resources/theme/HusCarousel.json
        resources/theme/HusBreadcrumb.json
        resources/theme/HusImage.json
        resources/theme/HusDateTimePicker.json
)

qt_standard_project_setup(REQUIRES 6.5)

qt6_add_shaders(${PROJECT_NAME} "shaders"
    PREFIX "/DrGraph"
    FILES
        shaders/effect1.vert
        shaders/effect1.frag
        shaders/effect2.vert
        shaders/effect2.frag
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER DrGraph.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE  #VSCode 打印需要屏蔽此属性
)

target_include_directories(${PROJECT_NAME} PRIVATE
    cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Quick
    # HuskarUIBasic
    # $<$<BOOL:${BUILD_HUSKARUI_STATIC_LIBRARY}>:HuskarUIBasicPlugin>
)

# # if (BUILD_HUSKARUI_STATIC_LIBRARY)
# #     target_compile_definitions(${PROJECT_NAME} PRIVATE BUILD_HUSKARUI_STATIC_LIBRARY)
# # endif()

# Deploy Script
if(CMAKE_BUILD_TYPE MATCHES "Release")
    if(APPLE)
        find_program(QT_DEPLOY_QT NAMES macdeployqt)
        set(QT_DEPLOY_ARGS
            ${CMAKE_SOURCE_DIR}/package/${PROJECT_NAME}.app
            --qmldir=${CMAKE_CURRENT_LIST_DIR}
            --no-opengl-sw
            --no-widgets
            --no-virtualkeyboard
            --no-quick3dutils
            --no-quickcontrols2windowsstyleimpl
            --no-quickcontrols2fusion
            --no-quickcontrols2fusionstyleimpl
            --no-quickcontrols2material
            --no-quickcontrols2materialstyleimpl
            --no-quickcontrols2universal
            --no-quickcontrols2universalstyleimpl
            --no-quickcontrols2imagine
            --no-quickcontrols2imaginestyleimpl
            --no-translations
        )
        add_custom_target(Script-DeployRelease
                COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_SOURCE_DIR}/package
                COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_RUNTIME_OUTPUT_DIRECTORY} ${CMAKE_SOURCE_DIR}/package
                COMMAND ${QT_DEPLOY_QT} ${QT_DEPLOY_ARGS}
                COMMENT "MacOs Deploying Qt Dependencies After Build........."
                SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/CMakeLists.txt
                WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        )
        add_dependencies(Script-DeployRelease ${PROJECT_NAME})
    endif()
    if(WIN32)
        find_program(QT_DEPLOY_QT NAMES windeployqt)
        set(QT_DEPLOY_ARGS
            --qmldir=${CMAKE_CURRENT_LIST_DIR}
            --plugindir=${CMAKE_SOURCE_DIR}/../output/bin/plugins
            --no-opengl-sw
            --no-widgets
            --no-virtualkeyboard
            --no-quick3dutils
            --no-quickcontrols2windowsstyleimpl
            --no-quickcontrols2fusion
            --no-quickcontrols2fusionstyleimpl
            --no-quickcontrols2material
            --no-quickcontrols2materialstyleimpl
            --no-quickcontrols2universal
            --no-quickcontrols2universalstyleimpl
            --no-quickcontrols2imagine
            --no-quickcontrols2imaginestyleimpl
            --no-translations
            --compiler-runtime
            ${CMAKE_SOURCE_DIR}/../output/bin/${CMAKE_BUILD_TYPE}/${PROJECT_NAME}.exe
        )
        add_custom_target(Script-DeployRelease
                COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_SOURCE_DIR}/../output/bin
                COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_RUNTIME_OUTPUT_DIRECTORY} ${CMAKE_SOURCE_DIR}/../output/bin/${CMAKE_BUILD_TYPE}
                COMMAND ${CMAKE_COMMAND} -E rm -f "${CMAKE_SOURCE_DIR}/../output/bin/${CMAKE_BUILD_TYPE}/${PROJECT_NAME}.qmltypes"
                COMMAND ${CMAKE_COMMAND} -E rm -f "${CMAKE_SOURCE_DIR}/../output/bin/${CMAKE_BUILD_TYPE}/${PROJECT_NAME}_qml_module_dir_map.qrc"
                COMMAND ${CMAKE_COMMAND} -E rm -f "${CMAKE_SOURCE_DIR}/../output/bin/${CMAKE_BUILD_TYPE}/qmldir"
                # COMMAND ${CMAKE_COMMAND} -E copy ${Qt6_DIR}/../../../bin/HuskarUIBasic.dll ${CMAKE_SOURCE_DIR}/../output/bin/${CMAKE_BUILD_TYPE}
                COMMAND ${QT_DEPLOY_QT} ${QT_DEPLOY_ARGS}
                COMMENT "Windows Deploying Qt Dependencies After Build........."
                SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/CMakeLists.txt
                WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        )
        add_dependencies(Script-DeployRelease ${PROJECT_NAME})
    endif()
endif()
