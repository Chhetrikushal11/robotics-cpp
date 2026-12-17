cmake_minimum_required(VERSION 3.8)
project(string_service_demo)

find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "srv/Echo.srv"
)

ament_package()