cmake_minimum_required(VERSION 3.8)
project(onboard_detector)

# Default to C++17
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(image_transport REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(vision_msgs REQUIRED)
find_package(pcl_ros REQUIRED)
find_package(pcl_conversions REQUIRED)
find_package(message_filters REQUIRED)
find_package(std_msgs REQUIRED)
find_package(gazebo_msgs REQUIRED)
find_package(OpenCV REQUIRED)
find_package(Eigen3 REQUIRED)
find_package(PCL REQUIRED)

include_directories(
  include
  ${OpenCV_INCLUDE_DIRS}
  ${EIGEN3_INCLUDE_DIRS}
  ${PCL_INCLUDE_DIRS}
)

# Dependencies list for targets
set(dependencies
  rclcpp
  sensor_msgs
  geometry_msgs
  nav_msgs
  visualization_msgs
  image_transport
  cv_bridge
  vision_msgs
  pcl_ros
  pcl_conversions
  message_filters
  std_msgs
  gazebo_msgs
)

add_executable(dynamic_detector_node
  dynamic_detector_node.cpp
  dynamicDetector.cpp
  dbscan.cpp
  kalmanFilter.cpp
  uvDetector.cpp
)

ament_target_dependencies(dynamic_detector_node
  ${dependencies}
)

target_link_libraries(dynamic_detector_node
  ${OpenCV_LIBRARIES}
  ${PCL_LIBRARIES}
)

install(TARGETS
  dynamic_detector_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  include/
  DESTINATION include
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()

