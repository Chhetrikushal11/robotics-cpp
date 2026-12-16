#include <memory>
#include <string>
#include <chrono>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class MinimalSubscriber : public rclcpp::Node
{
  public:
    MinimalSubscriber():
    Node{"minimal_subscriber"}
    {
      // create a suscriber
      subscriber_ = this-> create_subscription<std_msgs::msg::String>("topic", 10, [this](const std_msgs::msg::String&  msg){this->topic_callback(msg);});
      RCLCPP_INFO(this->get_logger(), "Subscriber has been created.");
    }
   private:
     void topic_callback(const std_msgs::msg::String& msg) const
     {
       RCLCPP_INFO(this->get_logger(), "Subscribing: '%s'", msg.data.c_str());
 
     }
   
     rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscriber_;
   
 };

int main(int argc,char* argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<MinimalSubscriber>());
    rclcpp::shutdown();
    return 0;
}