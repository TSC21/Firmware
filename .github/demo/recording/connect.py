"""The ground station: python3 -i connect.py"""
import os
from mavsdk import ComponentType, Configuration, Mavsdk, log_subscribe
from mavsdk.plugins.action import Action

log_subscribe(lambda *_: True)  # MAVSDK's own log stays out of the way
mavsdk = Mavsdk(Configuration.create_with_component_type(ComponentType.GROUND_STATION))
mavsdk.add_any_connection(os.environ["URL"])
action = Action(mavsdk.first_autopilot(timeout_s=30))
print("Connected to PX4 over UDP")
open(os.environ["CONNECTED"], "w").write("yes")
