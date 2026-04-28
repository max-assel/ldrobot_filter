cmake_minimum_required(VERSION 3.10)
project(ldrobot_filter)

add_compile_options(-std=c++17)

##########
# OpenMP #
##########

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fopenmp")

find_package(OpenMP REQUIRED)
if(OPENMP_FOUND)
  message(STATUS "OPENMP FOUND")
  set(OpenMP_FLAGS ${OpenMP_CXX_FLAGS})
  set(OpenMP_LIBS gomp)
endif()

find_package(ament_cmake REQUIRED)

################
# Dependencies #
################
set(dependencies
    rclcpp
    sensor_msgs
)

foreach(dependency IN ITEMS ${dependencies})
  find_package(${dependency} REQUIRED)
endforeach()

find_package(Boost REQUIRED COMPONENTS system)
find_package(Eigen3 REQUIRED)

###########
## Build ##
###########

## Specify additional locations of header files
## Your package locations should be listed before other locations
include_directories(
  include
  ${EIGEN3_INCLUDE_DIRS}
)

###########
# Library #
###########

add_library(${PROJECT_NAME} SHARED
  src/ScanFilter.cpp
)


ament_target_dependencies(${PROJECT_NAME}
  ${dependencies}
)
target_link_libraries(${PROJECT_NAME})

# Gazebo sim executable
add_executable(rplidar_filter_node src/ScanFilterNode.cpp)
ament_target_dependencies(rplidar_filter_node
	${dependencies}
)
target_link_libraries(rplidar_filter_node ${PROJECT_NAME} )

#############
## Install ##
#############

install(
  TARGETS ${PROJECT_NAME}
  EXPORT export_${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
  INCLUDES DESTINATION include/${PROJECT_NAME}
)

install(
  TARGETS 
        rplidar_filter_node
        DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY include/ 
  DESTINATION include/${PROJECT_NAME}
)

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}/
)

ament_export_dependencies(${dependencies})  
ament_export_include_directories("include/${PROJECT_NAME}")
ament_export_targets(export_${PROJECT_NAME} HAS_LIBRARY_TARGET)
ament_package()