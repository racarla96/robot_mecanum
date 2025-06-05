import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
import math
import time

class TrajectoryFollower(Node):
    def __init__(self):
        super().__init__('trajectory_follower')
        self.publisher_ = self.create_publisher(Twist, '/micro_ros_arduino_twist_subscriber', 10)

        # Define la trayectoria: lista de puntos [x, y]
        self.waypoints = [
            [0.0, 0.0],
            [1.0, 0.0],
            [1.0, 1.0],
            [0.0, 1.0],
            [0.0, 0.0]
        ]

        self.v_max = 0.2  # m/s
        self.loop_rate = 10  # Hz

        self.follow_trajectory()

    def follow_trajectory(self):
        for i in range(len(self.waypoints) - 1):
            start = self.waypoints[i]
            end = self.waypoints[i + 1]

            dx = end[0] - start[0]
            dy = end[1] - start[1]
            distance = math.hypot(dx, dy)

            if distance == 0:
                continue

            # Calcula duración y velocidades
            duration = distance / self.v_max
            vx = (dx / distance) * self.v_max
            vy = (dy / distance) * self.v_max

            self.get_logger().info(f"Moviendo de {start} a {end} con v=({vx:.2f}, {vy:.2f}) por {duration:.2f}s")

            twist = Twist()
            twist.linear.x = vx
            twist.linear.y = vy
            twist.angular.z = 0.0

            t_start = time.time()
            while time.time() - t_start < duration:
                self.publisher_.publish(twist)
                time.sleep(1.0 / self.loop_rate)

            # Detener el robot entre segmentos
            self.stop_robot()
            time.sleep(0.5)

        self.get_logger().info("Trayectoria completada.")
        self.stop_robot()

    def stop_robot(self):
        twist = Twist()
        self.publisher_.publish(twist)

def main(args=None):
    rclpy.init(args=args)
    node = TrajectoryFollower()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
