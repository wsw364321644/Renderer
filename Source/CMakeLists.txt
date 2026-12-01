cmake_minimum_required(VERSION 3.16)

set(TARGET_NAME Editor)

AddSourceFolder(RECURSE PUBLIC "${PROJECT_SOURCE_DIR}/Source/Runtime/Launch/Public")
AddSourceFolder(RECURSE "${PROJECT_SOURCE_DIR}/Source/Runtime/Launch/Private")

if(WIN32)
    AddSourceFolder(PRIVATE "${PROJECT_SOURCE_DIR}/Source/Runtime/Launch/Resources/Windows")
endif()

AddSourceFolder(RECURSE PUBLIC "${PROJECT_SOURCE_DIR}/Source/Runtime/ApplicationCore/Public")
AddSourceFolder(RECURSE "${PROJECT_SOURCE_DIR}/Source/Runtime/ApplicationCore/Private/")

AddSourceFolder(RECURSE PUBLIC "${PROJECT_SOURCE_DIR}/Source/Runtime/InputCore/Public")
AddSourceFolder(RECURSE "${PROJECT_SOURCE_DIR}/Source/Runtime/InputCore/Private")

AddSourceFolder(RECURSE PUBLIC "${PROJECT_SOURCE_DIR}/Source/Runtime/Core/Public")
AddSourceFolder(RECURSE "${PROJECT_SOURCE_DIR}/Source/Runtime/Core/Private")

AddSourceFolder(RECURSE PUBLIC "${PROJECT_SOURCE_DIR}/Source/Runtime/Engine/Public")
AddSourceFolder(RECURSE "${PROJECT_SOURCE_DIR}/Source/Runtime/Engine/Private")

AddSourceFolder(RECURSE PUBLIC "${PROJECT_SOURCE_DIR}/Source/Runtime/Renderer/Public")
AddSourceFolder(RECURSE "${PROJECT_SOURCE_DIR}/Source/Runtime/Renderer/Private")

AddSourceFolder(RECURSE PUBLIC "${PROJECT_SOURCE_DIR}/Source/Runtime/Slate/Public")
AddSourceFolder(RECURSE "${PROJECT_SOURCE_DIR}/Source/Runtime/Slate/Private")

AddSourceFolder(RECURSE PUBLIC "${PROJECT_SOURCE_DIR}/Source/Runtime/D3D12RHI/Public")
AddSourceFolder(RECURSE "${PROJECT_SOURCE_DIR}/Source/Runtime/D3D12RHI/Private")

AddSourceFolder(RECURSE PRIVATE "${PROJECT_SOURCE_DIR}/Source/Editor/Public")
AddSourceFolder(RECURSE "${PROJECT_SOURCE_DIR}/Source/Editor/Private")

source_group(TREE ${PROJECT_SOURCE_DIR} FILES ${SourceFiles})

file(GLOB_RECURSE VERTEX_SHADER_FILES LIST_DIRECTORIES false CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/Shaders/Vertex/*.hlsl")
file(GLOB_RECURSE PIXEL_SHADER_FILES LIST_DIRECTORIES false CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/Shaders/Pixel/*.hlsl")
file(GLOB_RECURSE COMPUTE_SHADER_FILES LIST_DIRECTORIES false CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/Shaders/Compute/*.hlsl")
set(SHADER_FILES
    ${VERTEX_SHADER_FILES}
    ${PIXEL_SHADER_FILES}
    ${COMPUTE_SHADER_FILES}
)
source_group(TREE ${PROJECT_SOURCE_DIR} FILES ${SHADER_FILES})

set_source_files_properties(${SHADER_FILES}
    PROPERTIES
    VS_SHADER_OBJECT_FILE_NAME "${CMAKE_INSTALL_PREFIX}/bin/Data/Shaders/%(Filename).cso"
    VS_SHADER_MODEL 6.0
    VS_SHADER_DISABLE_OPTIMIZATIONS $<$<CONFIG:Debug>:ON>
    VS_SHADER_ENABLE_DEBUG $<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:ON>
    VS_SHADER_FLAGS $<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:-Qembed_debug>
)

set_source_files_properties(${VERTEX_SHADER_FILES}
    PROPERTIES
    VS_SHADER_TYPE Vertex
)

set_source_files_properties(${PIXEL_SHADER_FILES}
    PROPERTIES
    VS_SHADER_TYPE Pixel
)
set_source_files_properties(${COMPUTE_SHADER_FILES}
    PROPERTIES
    VS_SHADER_TYPE Compute
)

add_executable(${TARGET_NAME} WIN32 ${SHADER_FILES})

set_target_properties(${TARGET_NAME} PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_BINDIR})
target_compile_features(${TARGET_NAME} PRIVATE cxx_std_23)

AddTargetInclude(${TARGET_NAME})
AddTargetInstall(${TARGET_NAME} Renderer)

target_link_libraries(${TARGET_NAME} PRIVATE UTILPP::simple_utilpp)
target_link_libraries(${TARGET_NAME} PRIVATE UTILPP::simple_logger)
target_link_libraries(${TARGET_NAME} PRIVATE Pal::Sigslot)
target_link_libraries(${TARGET_NAME} PRIVATE Microsoft::DirectXTex)
target_link_libraries(${TARGET_NAME} PRIVATE Microsoft::DirectXTK)
target_link_libraries(${TARGET_NAME} PRIVATE assimp::assimp)
#target_link_libraries(${TARGET_NAME} PRIVATE gainputstatic)
target_link_libraries(${TARGET_NAME} PRIVATE glm::glm)
target_link_libraries(${TARGET_NAME} PRIVATE imgui::imgui_a)
target_link_libraries(${TARGET_NAME} PRIVATE SDL3::SDL3-static)
target_link_libraries(${TARGET_NAME} PRIVATE D3D12::d3d12)
target_link_libraries(${TARGET_NAME} PRIVATE DXGI::dxgi)
target_link_libraries(${TARGET_NAME} PRIVATE D3DCompiler::d3dcompiler)
target_link_libraries(${TARGET_NAME} PRIVATE DXGUID::dxguid)
target_link_libraries(${TARGET_NAME} PRIVATE XInput::xinput)


#get_directory_property(ASSIMP_RUNTIME_OUTPUT_DIRECTORY DIRECTORY ${PROJECT_SOURCE_DIR}/ThirdParty/assimp DEFINITION ASSIMP_RUNTIME_OUTPUT_DIRECTORY)

#add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
#    COMMAND ${CMAKE_COMMAND} -E copy_directory ${ASSIMP_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIGURATION> ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIGURATION>)

#set( COMMAND_ARGUMENTS "-wd \"${PROJECT_SOURCE_DIR}\"" )
#configure_file(${TARGET_NAME}.vcxproj.user.in ${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.vcxproj.user @ONLY)
