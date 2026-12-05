"""Shared pytest configuration for the boot integration tests.

The boot executable is instructed to keep its window hidden so that test
runs never activate windows or steal focus from the user. Posted messages
reach hidden windows identically, so the integration coverage is unchanged.
"""
import os

os.environ["GPM2_HEADLESS"] = "1"
