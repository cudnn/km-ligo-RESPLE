#pragma once

#ifdef USE_ROS_2
using MsgPointCloud = sensor_msgs::msg::PointCloud;
using MsgPointCloud2 = sensor_msgs::msg::PointCloud2;
using MsgPointCloud2SharedPtr = sensor_msgs::msg::PointCloud2::SharedPtr;
using MsgPointCloud2ConstPtr = sensor_msgs::msg::PointCloud2::SharedPtr;
using MsgLivoxCustomMsg = livox_ros_driver::msg::CustomMsg;
using MsgLivoxCustomMsgSharedPtr = livox_ros_driver::msg::CustomMsg::SharedPtr;
using MsgLivoxCustomMsgConstPtr = livox_ros_driver::msg::CustomMsg::SharedPtr;
using MsgLivox2CustomMsg = livox_ros_driver2::msg::CustomMsg;
using MsgLivox2CustomMsgSharedPtr = livox_ros_driver2::msg::CustomMsg::SharedPtr;
using MsgLivox2CustomMsgConstPtr = livox_ros_driver2::msg::CustomMsg::SharedPtr;
using MsgInterfacesCustomMsg = livox_interfaces::msg::CustomMsg;
using MsgInterfacesCustomMsgSharedPtr = MsgInterfacesCustomMsg::SharedPtr;
using MsgInterfacesCustomMsgConstPtr = MsgInterfacesCustomMsg::SharedPtr;
using MsgTransformStamped = geometry_msgs::msg::TransformStamped;
using MsgInt64 = std_msgs::msg::Int64;
using MsgInt64SharedPtr = std_msgs::msg::Int64::SharedPtr;
using MsgInt64ConstPtr = std_msgs::msg::Int64::SharedPtr;
using MsgImu = sensor_msgs::msg::Imu;
using MsgImuSharedPtr = sensor_msgs::msg::Imu::SharedPtr;
using MsgImuConstPtr = sensor_msgs::msg::Imu::SharedPtr;
using MsgPath = nav_msgs::msg::Path;
using MsgOdometry = nav_msgs::msg::Odometry;
using MsgEstimate = estimate_msgs::msg::Estimate;
using MsgEstimateSharedPtr = estimate_msgs::msg::Estimate::SharedPtr;
using MsgEstimateConstPtr = estimate_msgs::msg::Estimate::SharedPtr;
using MsgKnot = estimate_msgs::msg::Knot;
using MsgSpline = estimate_msgs::msg::Spline;
using RosTime = rclcpp::Time;
using RosRate = rclcpp::Rate;
#else
using MsgKnot = estimate_msgs::Knot;
using MsgSpline = estimate_msgs::Spline;
using MsgEstimate = estimate_msgs::Estimate;
using MsgEstimateSharedPtr = estimate_msgs::Estimate::Ptr;
using MsgEstimateConstPtr = estimate_msgs::Estimate::ConstPtr;
using MsgInt64 = std_msgs::Int64;
using MsgInt64SharedPtr = std_msgs::Int64::Ptr;
using MsgInt64ConstPtr = std_msgs::Int64::ConstPtr;
using MsgImu = sensor_msgs::Imu;
using MsgImuSharedPtr = sensor_msgs::Imu::Ptr;
using MsgImuConstPtr = sensor_msgs::Imu::ConstPtr;
using MsgPath = nav_msgs::Path;
using MsgOdometry = nav_msgs::Odometry;
using MsgPointCloud = sensor_msgs::PointCloud;
using MsgPointCloud2 = sensor_msgs::PointCloud2;
using MsgPointCloud2SharedPtr = sensor_msgs::PointCloud2::Ptr;
using MsgPointCloud2ConstPtr = sensor_msgs::PointCloud2::ConstPtr;
using MsgLivoxCustomMsg = livox_ros_driver::CustomMsg;
using MsgLivoxCustomMsgSharedPtr = MsgLivoxCustomMsg::Ptr;
using MsgLivoxCustomMsgConstPtr = MsgLivoxCustomMsg::ConstPtr;
using MsgLivox2CustomMsg = livox_ros_driver2::CustomMsg;
using MsgLivox2CustomMsgSharedPtr = MsgLivox2CustomMsg::Ptr;
using MsgLivox2CustomMsgConstPtr = MsgLivox2CustomMsg::ConstPtr;
using MsgInterfacesCustomMsg = livox_interfaces::CustomMsg;
using MsgInterfacesCustomMsgSharedPtr = MsgInterfacesCustomMsg::Ptr;
using MsgInterfacesCustomMsgConstPtr = MsgInterfacesCustomMsg::ConstPtr;
using MsgTransformStamped = geometry_msgs::TransformStamped;
using MsgTransformStampedSharedPtr = MsgTransformStamped::Ptr;
using RosTime = ros::Time;
using RosRate = ros::Rate;
#endif


#ifdef USE_ROS_2
template <typename T>
using RosSubscriber = rclcpp::Subscription<T>;
template <typename T>
using RosSubscriberSharedPtr = rclcpp::Subscription<T>::SharedPtr;
template <typename T>
using RosPublisher = ros::Publisher<T>;
template <typename T>
using RosPublisherSharedPtr = ros::Publisher<T>::SharedPtr;
#endif
#ifdef USE_ROS_1
template <typename T>
using RosSubscriber = ros::Subscriber;
template <typename T>
using RosSubscriberSharedPtr = std::shared_ptr<ros::Subscriber>;
template <typename T>
using RosPublisher = ros::Publisher;
template <typename T>
using RosPublisherSharedPtr = std::shared_ptr<ros::Publisher>;
#endif

inline bool ros_ok ()
{
#ifdef USE_ROS_2
    return rclcpp::ok();
#else
    return ros::ok();
#endif
}
template <typename T>
inline int64_t toRosTimeSec ( T stamp )
{
#ifdef USE_ROS_2
    return RosTime(stamp).seconds();
#else
    return stamp.toSec();
#endif
}
template <typename T>
inline int64_t toRosTimeNs ( T stamp )
{
#ifdef USE_ROS_2
    return RosTime(stamp).nanoseconds();
#else
    return ros::Time(stamp).toNSec();
#endif
}

inline RosTime RosTimeFromNs ( const int64_t & t_ns )
{
#ifdef USE_ROS_2
    return RosTime(t_ns);
#else
    const int64_t t_sec = t_ns / 1e9;
    const int64_t t_nsec = t_ns - t_sec * 1e9;
    return ros::Time(t_sec,t_nsec);
#endif
}
//inline RosTime RosTimeFromNs ( const uint64_t & t_ns )
//{
//    return RosTimeFromNs ( t_ns );
//}

inline RosTime RosTimeFromNs ( const RosTime & t )
{
    return RosTimeFromNs(toRosTimeNs(t));
}
