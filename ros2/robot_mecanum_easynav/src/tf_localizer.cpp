// Localizador de EasyNav para mapear y navegar a la vez: la pose la da un SLAM externo (slam_toolbox o SLAMKit),
// que publica el TF map -> odom. Aquí solo se compone con odom -> base_footprint y se entrega a EasyNav.
// No publica ningún TF: map -> odom es del SLAM.

#include <cmath>
#include <optional>
#include <string>

#include "easynav_common/Parameters.hpp"
#include "easynav_common/RTTFBuffer.hpp"
#include "easynav_core/LocalizerMethodBase.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "pluginlib/class_list_macros.hpp"
#include "tf2/LinearMath/Transform.hpp"
#include "tf2/utils.hpp"
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"

namespace robot_mecanum_easynav
{

class TfLocalizer : public easynav::LocalizerMethodBase
{
public:
  void on_initialize() override
  {
    const auto name = get_plugin_name();
    auto node = get_node();
    easynav::declare_parameter_if_absent(*node, name + ".std_dev_xy", std_dev_xy_);
    easynav::declare_parameter_if_absent(*node, name + ".std_dev_yaw", std_dev_yaw_);
    easynav::declare_parameter_if_absent(*node, name + ".slam_timeout", slam_timeout_s_);
    node->get_parameter(name + ".std_dev_xy", std_dev_xy_);
    node->get_parameter(name + ".std_dev_yaw", std_dev_yaw_);
    node->get_parameter(name + ".slam_timeout", slam_timeout_s_);
  }

  // Los dos ciclos corren en hilos distintos; con el de tiempo real basta para mantener la pose al día.
  void update_rt(easynav::NavState & nav_state) override
  {
    auto buffer = easynav::RTTFBuffer::getInstance();
    const auto & frames = buffer->get_tf_info();
    auto node = get_node();

    // Se piden por separado: si el SLAM va más lento que la odometría, la pose sigue avanzando con la odometría.
    geometry_msgs::msg::TransformStamped map_odom, odom_base;
    try {
      map_odom = buffer->lookupTransform(frames.map_frame, frames.odom_frame, tf2::TimePointZero);
      odom_base = buffer->lookupTransform(frames.odom_frame, frames.robot_footprint_frame, tf2::TimePointZero);
    } catch (const tf2::TransformException & ex) {
      RCLCPP_WARN_THROTTLE(
        node->get_logger(), *node->get_clock(), 5000, "TfLocalizer: aún no hay pose del SLAM: %s", ex.what());
      return;
    }

    const rclcpp::Time stamp(odom_base.header.stamp, RCL_ROS_TIME);
    const double slam_age = (stamp - rclcpp::Time(map_odom.header.stamp, RCL_ROS_TIME)).seconds();
    if (slam_age > slam_timeout_s_) {
      RCLCPP_WARN_THROTTLE(
        node->get_logger(), *node->get_clock(), 5000,
        "TfLocalizer: el SLAM lleva %.1f s sin publicar %s -> %s; la pose avanza solo con la odometría.",
        slam_age, frames.map_frame.c_str(), frames.odom_frame.c_str());
    }

    tf2::Transform tf_map_odom, tf_odom_base;
    tf2::fromMsg(map_odom.transform, tf_map_odom);
    tf2::fromMsg(odom_base.transform, tf_odom_base);
    updateTwist(tf_odom_base, stamp);

    nav_msgs::msg::Odometry pose;
    pose.header.stamp = odom_base.header.stamp;
    pose.header.frame_id = frames.map_frame;
    pose.child_frame_id = frames.robot_footprint_frame;
    tf2::toMsg(tf_map_odom * tf_odom_base, pose.pose.pose);
    pose.pose.covariance[0] = pose.pose.covariance[7] = std_dev_xy_ * std_dev_xy_;
    pose.pose.covariance[35] = std_dev_yaw_ * std_dev_yaw_;
    pose.twist.twist = twist_;
    nav_state.set("robot_pose", pose);
  }

  void update(easynav::NavState &) override {}

private:
  // El TF no trae velocidad: sale del movimiento entre dos muestras de la odometría, en el frame del robot.
  void updateTwist(const tf2::Transform & odom_base, const rclcpp::Time & stamp)
  {
    if (last_odom_ && stamp <= last_stamp_) {return;}
    if (last_odom_) {
      const double dt = (stamp - last_stamp_).seconds();
      const tf2::Transform delta = last_odom_->inverseTimes(odom_base);
      twist_.linear.x = delta.getOrigin().x() / dt;
      twist_.linear.y = delta.getOrigin().y() / dt;
      twist_.angular.z = tf2::getYaw(delta.getRotation()) / dt;
    }
    last_odom_ = odom_base;
    last_stamp_ = stamp;
  }

  double std_dev_xy_ = 0.05;
  double std_dev_yaw_ = 0.05;
  double slam_timeout_s_ = 2.0;

  std::optional<tf2::Transform> last_odom_;
  rclcpp::Time last_stamp_{0, 0, RCL_ROS_TIME};
  geometry_msgs::msg::Twist twist_;
};

}  // namespace robot_mecanum_easynav

PLUGINLIB_EXPORT_CLASS(robot_mecanum_easynav::TfLocalizer, easynav::LocalizerMethodBase)
