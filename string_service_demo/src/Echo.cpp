#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "string_service_demo/srv/echo.hpp"

using Echo = string_service_demo::srv::Echo;
using MsgString = std_msgs::msg::String;

class EchoServer: public rclcpp::Node
{
  public:
    EchoServer()
    : Node{"echo_server"}
    {
    // create a publisher with topic named chatter
      publisher_ = this->create_publisher<MsgString>("chatter", 10);
      
     // create a service named server 
     service_ = this->create_service<Echo>("echo",
                       [this](const std::shared_ptr<Echo::Request> request,
                       const std::shared_ptr<Echo::Response> response){handle_request(request, response)});
      RCLCPP_INFO(get_logger(),"Ready: send a string to /echo");
      };
    private:
      void handle_request(const std::shared_ptr<Echo::Request> request,
                       const std::shared_ptr<Echo::Response> response)
      {
      // step 1: read the string from the request
        RCLCPP_INFO(get_logger(),"Received: '%s'", request->message.c_str());
        
       // step 2: Publish that same stirng to the chatter topc
       MsgString msg;
       msg.data = request->message;
       publisher_ -> publish(msg);
       
       // step 3 fill in the response
       response->success = true;
       response->reply = "Published your message to  /chatter";
      }
      
      rclcpp::Publisher<MsgString>::SharedPtr publisher_;
      rclcpp::Service<Echo>::SharedPtr service_;

};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<EchoServer>());
  rclcpp::shutdown();
  return 0;
}