cmake_minimum_required(VERSION 3.5)
project(estimate_msgs)

if(DEFINED ENV{ROS_VERSION} AND "$ENV{ROS_VERSION}" STREQUAL "1")
set(ROS_VERSION 1)
find_package(catkin REQUIRED COMPONENTS roscpp std_msgs geometry_msgs message_generation )

add_message_files(DIRECTORY msg FILES Spline.msg)
add_message_files(DIRECTORY msg FILES Knot.msg)
add_message_files(DIRECTORY msg FILES Calib.msg)
add_message_files(DIRECTORY msg FILES Estimate.msg)

generate_messages(DEPENDENCIES std_msgs geometry_msgs )
catkin_package(CATKIN_DEPENDS message_runtime std_msgs geometry_msgs)

elseif(DEFINED ENV{ROS_VERSION} AND "$ENV{ROS_VERSION}" STREQUAL "2")
set(ROS_VERSION 2)

find_package(ament_cmake REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/Spline.msg"
  "msg/Knot.msg"
  "msg/Calib.msg"
  "msg/Estimate.msg"
  DEPENDENCIES std_msgs geometry_msgs
  LIBRARY_NAME ${PROJECT_NAME}
 )

ament_export_dependencies(rosidl_default_runtime)

ament_package()
endif()
