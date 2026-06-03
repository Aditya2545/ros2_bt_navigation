#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
import csv, os, datetime

class MissionLogger(Node):
    def __init__(self):
        super().__init__("mission_logger")
        self.sub = self.create_subscription(String, "/mission_event", self.cb, 10)
        log_dir = os.path.expanduser("~/mission_logs")
        os.makedirs(log_dir, exist_ok=True)
        fname = datetime.datetime.now().strftime("%Y%m%d_%H%M%S") + "_mission.csv"
        self.csv = open(os.path.join(log_dir, fname), "w", newline="")
        self.writer = csv.writer(self.csv)
        self.writer.writerow(["timestamp", "event"])
        self.get_logger().info(f"Logging to {self.csv.name}")

    def cb(self, msg):
        ts = datetime.datetime.now().isoformat()
        self.writer.writerow([ts, msg.data])
        self.csv.flush()
        self.get_logger().info(f"[{ts}] {msg.data}")

def main(args=None):
    rclpy.init(args=args)
    node = MissionLogger()
    try:
        rclpy.spin(node)
    finally:
        node.csv.close()
        rclpy.shutdown()

if __name__ == "__main__":
    main()
