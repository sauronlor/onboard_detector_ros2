#ifndef ONBOARD_DETECTOR_UTILS_H
#define ONBOARD_DETECTOR_UTILS_H

#include <iomanip>
#include <cmath>

#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Matrix3x3.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <geometry_msgs/msg/quaternion.hpp>

#include <Eigen/Eigen>

namespace onboardDetector {

constexpr double PI_const = 3.141592653589793;

struct box3D
{
    float x, y, z;
    float x_width, y_width, z_width;
    float id;
    float Vx, Vy;
    float Ax, Ay;
    bool is_human = false;
    bool is_dynamic = false;
    bool fix_size = false;
    bool is_dynamic_candidate = false;
};

/**
 * @brief Convert roll-pitch-yaw to quaternion
 */
inline geometry_msgs::msg::Quaternion
quaternion_from_rpy(double roll, double pitch, double yaw)
{
    if (yaw > PI_const) {
        yaw -= 2.0 * PI_const;
    }

    tf2::Quaternion q_tf;
    q_tf.setRPY(roll, pitch, yaw);

    return tf2::toMsg(q_tf);
}

/**
 * @brief Extract yaw from quaternion (returns yaw only)
 */
inline double
rpy_from_quaternion(const geometry_msgs::msg::Quaternion & quat)
{
    tf2::Quaternion q_tf;
    tf2::fromMsg(quat, q_tf);

    double roll, pitch, yaw;
    tf2::Matrix3x3(q_tf).getRPY(roll, pitch, yaw);
    return yaw;
}

/**
 * @brief Extract roll, pitch, yaw from quaternion
 */
inline void
rpy_from_quaternion(
    const geometry_msgs::msg::Quaternion & quat,
    double & roll,
    double & pitch,
    double & yaw)
{
    tf2::Quaternion q_tf;
    tf2::fromMsg(quat, q_tf);

    tf2::Matrix3x3(q_tf).getRPY(roll, pitch, yaw);
}

/**
 * @brief Angle between two vectors
 */
inline double
angleBetweenVectors(const Eigen::Vector3d & a,
                    const Eigen::Vector3d & b)
{
    return std::atan2(a.cross(b).norm(), a.dot(b));
}

}  // namespace onboardDetector

#endif
