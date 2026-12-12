#!/usr/bin/env python3
"""Run against the installed Software Properties Qt package in a disposable Kubuntu VM."""

from threading import Event
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from PyQt6.QtCore import QTimer
from PyQt6.QtWidgets import QApplication, QCheckBox, QComboBox, QRadioButton, QWidget

import softwareproperties
from softwareproperties.qt.SoftwarePropertiesQt import DetectDriverThread, SoftwarePropertiesQt


class UpdateControls:
    init_auto_update = SoftwarePropertiesQt.init_auto_update
    show_auto_update_level = SoftwarePropertiesQt.show_auto_update_level
    set_update_automation_level = SoftwarePropertiesQt.set_update_automation_level

    def __init__(self):
        self.window = QWidget()
        self.userinterface = SimpleNamespace(
            combobox_update_interval=QComboBox(self.window),
            checkbutton_auto_update=QCheckBox(self.window),
            radiobutton_updates_download=QRadioButton(self.window),
            radiobutton_updates_inst_sec=QRadioButton(self.window),
            radiobutton_updates_notify=QRadioButton(self.window),
        )
        self.level = softwareproperties.UPDATE_INST_SEC
        self.modified = False

    def get_update_interval(self):
        return 9

    def get_update_automation_level(self):
        return self.level

    def set_modified_config(self):
        self.modified = True


class UpdatePolicyTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.app = QApplication.instance() or QApplication([])

    def setUp(self):
        self.controls = UpdateControls()
        self.controls.init_auto_update()
        self.ui = self.controls.userinterface

    @patch("softwareproperties.SoftwareProperties.SoftwareProperties.set_update_automation_level")
    def test_showing_and_refreshing_policy_do_not_save(self, save):
        for level, radio in (
            (softwareproperties.UPDATE_INST_SEC, self.ui.radiobutton_updates_inst_sec),
            (softwareproperties.UPDATE_NOTIFY, self.ui.radiobutton_updates_notify),
            (softwareproperties.UPDATE_DOWNLOAD, self.ui.radiobutton_updates_download),
        ):
            with self.subTest(level=level):
                self.controls.level = level
                self.controls.show_auto_update_level()
                self.assertTrue(radio.isChecked())
                save.assert_not_called()
                self.assertFalse(self.controls.modified)
        self.assertEqual(self.ui.combobox_update_interval.currentIndex(), 4)

    @patch("softwareproperties.SoftwareProperties.SoftwareProperties.set_update_automation_level")
    def test_user_click_saves_selected_policy_once(self, save):
        self.controls.show_auto_update_level()
        save.reset_mock()
        self.ui.radiobutton_updates_download.click()
        save.assert_called_once_with(self.controls, softwareproperties.UPDATE_DOWNLOAD)
        self.assertTrue(self.controls.modified)


class DriverExitTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.app = QApplication.instance() or QApplication([])

    def run_event_loop(self, thread):
        QTimer.singleShot(0, self.app.quit)
        owner = SimpleNamespace(detect_driver_thread=thread)
        globals_ = SoftwarePropertiesQt.run.__globals__
        with patch.dict(globals_, {"kapp": self.app}):
            SoftwarePropertiesQt.run(owner)

    def test_exit_joins_active_detection(self):
        started = Event()
        release = Event()
        finished = Event()

        def detect():
            started.set()
            if release.wait(5):
                finished.set()

        thread = DetectDriverThread(SimpleNamespace(detect_drivers=detect))
        wait = thread.wait

        def release_and_wait():
            release.set()
            return wait()

        thread.start()
        try:
            self.assertTrue(started.wait(5))
            with patch.object(thread, "wait", side_effect=release_and_wait) as join:
                self.run_event_loop(thread)
                join.assert_called_once_with()
            self.assertTrue(finished.is_set())
            self.assertTrue(thread.isFinished())
        finally:
            release.set()
            wait()

    def test_exit_after_detection_finishes(self):
        thread = DetectDriverThread(SimpleNamespace(detect_drivers=lambda: None))
        thread.start()
        self.assertTrue(thread.wait(5000))
        self.run_event_loop(thread)
        self.assertTrue(thread.isFinished())

    def test_exit_without_starting_detection(self):
        self.run_event_loop(None)


if __name__ == "__main__":
    unittest.main()
