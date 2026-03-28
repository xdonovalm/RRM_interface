#include "rclcpp/rclcpp.hpp"
#include "donoval_interface/srv/my_service.hpp"
#include "trajectory_saver.hpp"

#include <memory>
#include <vector>
#include <functional>

class JointLogger : public rclcpp::Node
{
public:
    JointLogger() : Node("joint_logger"), point_id_(0)
    {
        service_ = this->create_service<donoval_interface::srv::MyService>(
            "my_service",
            std::bind(&JointLogger::my_service_callback,
                      this,
                      std::placeholders::_1,
                      std::placeholders::_2));

        RCLCPP_INFO(this->get_logger(), "My service is ready.");
    }

private:
    rclcpp::Service<donoval_interface::srv::MyService>::SharedPtr service_;
    int point_id_;

    void my_service_callback(
        const std::shared_ptr<donoval_interface::srv::MyService::Request> request,
        std::shared_ptr<donoval_interface::srv::MyService::Response> response)
    {
        double velocity = request->velocity;

        std::vector<double> joints = {1.0, 2.0, 3.0};

        bool ok = TrajectorySaver::savePoint(point_id_, joints, velocity);

        if (ok) {
            RCLCPP_INFO(this->get_logger(),
                        "Request received: %f, point %d saved",
                        request->velocity, point_id_);
            response->result = true;
            response->message = "Point stored successfully";
            point_id_++;
        } else {
            response->result = false;
            response->message = "Failed to store point";
        }
    }
};

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    auto logger = std::make_shared<JointLogger>();
    rclcpp::spin(logger);
    rclcpp::shutdown();
    return 0;
}