cmake_minimum_required(VERSION 3.5)
project(resple)

SET(CMAKE_BUILD_TYPE "RELEASE")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS} -std=c++17 -O3 -march=native -pthread -fopenmp -Wall -DEIGEN_INITIALIZE_MATRICES_BY_NAN")
#SET(CMAKE_BUILD_TYPE "RELWITHDEBINFO")
#SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS} -std=c++17 -O2 -g -pthread -fopenmp -Wall -DEIGEN_INITIALIZE_MATRICES_BY_NAN")

# Detect ROS version
if(DEFINED ENV{ROS_VERSION} AND "$ENV{ROS_VERSION}" STREQUAL "2")
    set(ROS_VERSION 2)
    add_definitions(-DUSE_ROS_2)
    message(STATUS "Building for ROS 2")
else()
    set(ROS_VERSION 1)
    add_definitions(-DUSE_ROS_1)
    message(STATUS "Building for ROS 1")
endif()

# Handle ROS 1 or ROS 2 dependencies
if(ROS_VERSION EQUAL 1)
  find_package(Eigen3 REQUIRED)
  find_package( catkin REQUIRED COMPONENTS
     roscpp std_msgs geometry_msgs sensor_msgs nav_msgs visualization_msgs std_srvs livox_interfaces livox_ros_driver livox_ros_driver2 estimate_msgs pcl_conversions pcl_ros tf2_ros)
  catkin_package( INCLUDE_DIRS include CATKIN_DEPENDS roscpp )
elseif(ROS_VERSION EQUAL 2)

find_package(ament_cmake REQUIRED)
find_package(builtin_interfaces REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(livox_interfaces REQUIRED)
find_package(livox_ros_driver REQUIRED)
find_package(livox_ros_driver2 REQUIRED)
find_package(Eigen3 REQUIRED)
find_package(estimate_msgs REQUIRED)
find_package(ament_lint_auto REQUIRED)
find_package(PCL REQUIRED)
find_package(pcl_conversions REQUIRED)
find_package(tf2_ros REQUIRED)

endif()

find_package(yaml-cpp REQUIRED)
find_package(OpenMP REQUIRED)
include(FindOpenMP)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")

link_directories(${PCL_LIBRARY_DIRS})
add_definitions(${PCL_DEFINITIONS})

if(ROS_VERSION EQUAL 2)
add_library(${PROJECT_NAME}
    src/Mapping.cpp
    src/RESPLE.cpp
)
ament_lint_auto_find_test_dependencies()
endif()

include_directories(
	include
	${EIGEN3_INCLUDE_DIR}
	${PCL_INCLUDE_DIRS})
add_executable(Mapping src/Mapping.cpp )
add_executable(RESPLE src/RESPLE.cpp include/ikd-Tree/ikd_Tree.cpp)

if(ROS_VERSION EQUAL 1)
  include_directories( ${catkin_INCLUDE_DIRS} )
  add_dependencies(RESPLE ${catkin_EXPORTED_TARGETS})
  add_dependencies(Mapping ${catkin_EXPORTED_TARGETS})

elseif(ROS_VERSION EQUAL 2)
ament_target_dependencies(${PROJECT_NAME}
	rclcpp
	std_msgs
	geometry_msgs
	nav_msgs
	sensor_msgs
	visualization_msgs
	std_srvs
	livox_interfaces
	livox_ros_driver
	livox_ros_driver2
	estimate_msgs
	pcl_conversions
	ament_lint_auto
	tf2_ros
)
target_link_libraries(RESPLE
		${PROJECT_NAME}
		${PCL_LIBRARIES}
		${YAML_CPP_LIBRARIES}
		${OpenMP_LIBS}
)
target_link_libraries(Mapping
		${PROJECT_NAME}
		${PCL_LIBRARIES}
		${YAML_CPP_LIBRARIES}
)
endif()
if(ROS_VERSION EQUAL 1)
    target_link_libraries(RESPLE ${PCL_LIBRARIES} ${YAML_CPP_LIBRARIES} ${OpenMP_LIBS} ${catkin_LIBRARIES})
    target_link_libraries(Mapping ${PCL_LIBRARIES} ${YAML_CPP_LIBRARIES} ${catkin_LIBRARIES})
endif()
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME})
install(DIRECTORY config
  DESTINATION share/${PROJECT_NAME})
install(TARGETS RESPLE
  DESTINATION lib/${PROJECT_NAME})
install(TARGETS Mapping
  DESTINATION lib/${PROJECT_NAME})

if(ROS_VERSION EQUAL 2)
ament_export_dependencies(rclcpp yaml-cpp message_runtime livox_ros_driver livox_ros_driver2 livox_interfaces)
ament_export_libraries(${PROJECT_NAME})
ament_package()
endif()
