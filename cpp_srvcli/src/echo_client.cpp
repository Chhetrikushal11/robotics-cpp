
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "string_service_demo/srv/echo.hpp"

using Echo = string_service_demo::srv::Echo;
using MsgString = std_msgs::msg::String;

using namespace std::chrono_literals;

class EchoClient : public rclcpp::Node
{
  public:
  EchoClient(): Node{"echo_client"}
  {
    client_ = create_client<Echo>("echo");
  }
  bool send_request(const std::string& message)
  {
    auto request = std::make_shared<Echo::Request>();
    request->message = message;
    while(!client_ -> wait_for_service(1s))
    {
      if(!rclcpp::ok())
      {
        RCLCPP_ERROR(rclcpp::get_logger("rclcpp"),"Interrupted while waiting for the service. Exiting.");
        return 0;
      }
      RCLCPP_INFO(rclcpp::get_logger("rclcpp"),"service not available, waiting again.....");
    }
    auto result = client_ -> async_send_request(request);
    
    // wait for the result
    if (rclcpp::spin_until_future_complete(shared_from_this(), result)== rclcpp::FutureReturnCode::SUCCESS)
    {
      RCLCPP_INFO(rclcpp::get_logger("rclcpp"),"%s", result.get()->reply.c_str() );
      return true;
    }
    RCLCPP_ERROR(rclcpp::get_logger("rclcpp"),"Failed to call service echo");
    return false;
  }
  private:
   rclcpp::Client<Echo>::SharedPtr client_;
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    if(argc != 2)
    {
        RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Usage: echo_client <message>");
      rclcpp::shutdown();
      return 1;
    }
    
    auto node = std::make_shared<EchoClient>(); 
    bool ok = node->send_request(argv[1]);
    rclcpp::shutdown();
    return ok ? 0:1;
 }