#!/usr/bin/env python3
"""Run against the installed Software Properties Qt package in a disposable Kubuntu VM."""

from types import SimpleNamespace
import unittest
from unittest.mock import patch

from PyQt6.QtWidgets import QApplication, QCheckBox, QComboBox, QRadioButton, QWidget

import softwareproperties
from softwareproperties.qt.SoftwarePropertiesQt import SoftwarePropertiesQt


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
        cls.app = QApplication([])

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


if __name__ == "__main__":
    unittest.main()
