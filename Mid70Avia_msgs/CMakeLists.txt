cmake_minimum_required(VERSION 3.5)
project(livox_ros_driver)

if(DEFINED ENV{ROS_VERSION} AND "$ENV{ROS_VERSION}" STREQUAL "1")
set(ROS_VERSION 1)
find_package(catkin REQUIRED COMPONENTS roscpp std_msgs message_generation )

add_message_files(DIRECTORY msg FILES CustomPoint.msg)
add_message_files(DIRECTORY msg FILES CustomMsg.msg)

generate_messages(DEPENDENCIES std_msgs )
catkin_package(CATKIN_DEPENDS message_runtime std_msgs )

elseif(DEFINED ENV{ROS_VERSION} AND "$ENV{ROS_VERSION}" STREQUAL "2")
set(ROS_VERSION 2)


find_package(ament_cmake REQUIRED)
find_package(std_msgs REQUIRED)
#find_package(builtin_interfaces REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/CustomPoint.msg"
  "msg/CustomMsg.msg"
  #DEPENDENCIES builtin_interfaces std_msgs
  DEPENDENCIES std_msgs  
  LIBRARY_NAME ${PROJECT_NAME}
 )
 

ament_export_dependencies(rosidl_default_runtime)

ament_package()

endif()
