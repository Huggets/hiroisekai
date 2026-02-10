cmake_minimum_required(VERSION 4.1)
project(Hiroisekai VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

add_executable(hiroisekai src/main.cpp
        src/graphics/Library.cpp
        src/graphics/Library.hpp
        src/graphics/vulkan/Instance.cpp
        src/graphics/vulkan/Instance.hpp
        src/graphics/Engine.cpp
        src/graphics/Engine.hpp
        src/graphics/RequirementException.cpp
        src/graphics/RequirementException.hpp
        src/Logger.cpp
        src/Logger.hpp
        src/graphics/vulkan/exception/VulkanException.cpp
        src/graphics/vulkan/exception/VulkanException.hpp
        src/graphics/vulkan/exception/UnknownVulkanFunctionException.cpp
        src/graphics/vulkan/exception/UnknownVulkanFunctionException.hpp
        src/graphics/vulkan/PhysicalDevice.cpp
        src/graphics/vulkan/PhysicalDevice.hpp
        src/graphics/vulkan/Device.cpp
        src/graphics/vulkan/Device.hpp
        src/graphics/vulkan/QueueCreationSelector.cpp
        src/graphics/vulkan/QueueCreationSelector.hpp
        src/graphics/vulkan/QueueFamily.hpp
        src/graphics/vulkan/QueueFamily.cpp
        src/graphics/vulkan/CommandPool.cpp
        src/graphics/vulkan/CommandPool.hpp
        src/graphics/vulkan/Queue.cpp
        src/graphics/vulkan/Queue.hpp
        src/graphics/vulkan/RenderPass.cpp
        src/graphics/vulkan/RenderPass.hpp
        src/graphics/Window.cpp
        src/graphics/Window.hpp
        src/graphics/vulkan/Pipeline.cpp
        src/graphics/vulkan/Pipeline.hpp
)
find_package(glfw3 3.4 REQUIRED)
find_package(Vulkan REQUIRED)
find_package(glslang REQUIRED)
# No need to link Vulkan explicitly as glfw handles it internally
target_link_libraries(hiroisekai glfw)

# Generate ProjectMetadata.hpp with project metadata
configure_file(ProjectMetadata.hpp.in ${CMAKE_BINARY_DIR}/generated/ProjectMetadata.hpp)
target_include_directories(hiroisekai PRIVATE ${CMAKE_BINARY_DIR}/generated)

option(ENABLE_VALIDATION_LAYERS "Enable Vulkan validation layers" OFF)
option(ENABLE_ASAN "Enable AddressSanitizer for memory leak and memory error detection" OFF)
option(ENABLE_VALGRIND "Add a custom target to run the executable under Valgrind" OFF)

# Enable Vulkan validation layers if requested
if (ENABLE_VALIDATION_LAYERS)
    target_compile_definitions(hiroisekai PRIVATE ENABLE_VALIDATION_LAYERS)
endif ()

# Memory leak and error detection with AddressSanitizer
if (ENABLE_ASAN)
    if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        message(STATUS "Enabling AddressSanitizer for target: hiroisekai")
        target_compile_options(hiroisekai PRIVATE
                -g
                -O1
                -fno-omit-frame-pointer
                -fsanitize=address,undefined,leak,null
        )
        target_link_options(hiroisekai PRIVATE -fsanitize=address,undefined,leak,null)
        # keep runtime symbol information
        target_compile_definitions(hiroisekai PRIVATE ASAN_ENABLED)
    else ()
        message(WARNING "AddressSanitizer not supported for this compiler (MSVC not supported in this snippet)")
    endif ()
endif ()

# Custom target to run the executable under Valgrind
if (ENABLE_VALGRIND)
    find_program(VALGRIND_EXECUTABLE valgrind)
    if (VALGRIND_EXECUTABLE)
        add_custom_target(valgrind_run
                COMMAND ${VALGRIND_EXECUTABLE} --leak-check=full --show-leak-kinds=all --track-origins=yes -- ./hiroisekai
                WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
                DEPENDS hiroisekai
                COMMENT "Running hiroisekai under Valgrind"
        )
    else ()
        message(WARNING "Valgrind not found on PATH")
    endif ()
endif ()

# Add a custom command to compile each shader file into SPIR-V binary format
file(GLOB SHADER_FILES "${CMAKE_SOURCE_DIR}/src/shaders/*.vert")
foreach(SHADER_FILE ${SHADER_FILES})
    get_filename_component(SHADER_NAME ${SHADER_FILE} NAME)
    set(SPIRV_OUTPUT "${CMAKE_BINARY_DIR}/shaders/${SHADER_NAME}.spv")
    add_custom_command(
            OUTPUT ${SPIRV_OUTPUT}
            COMMAND glslc ${SHADER_FILE} -o ${SPIRV_OUTPUT}
            DEPENDS ${SHADER_FILE}
            COMMENT "Compiling shader ${SHADER_NAME} to SPIR-V"
    )
    # Add the generated SPIR-V file as a dependency for the executable
    add_custom_target(${SHADER_NAME}_spirv ALL DEPENDS ${SPIRV_OUTPUT})
    add_dependencies(hiroisekai ${SHADER_NAME}_spirv)
endforeach()