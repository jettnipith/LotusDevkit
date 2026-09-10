module.exports = function(Blockly) {
  "use strict";

  Blockly.Blocks["ble_notify_begin"] = {
    init: function() {
      this.appendValueInput("NAME").setCheck("String").appendField("BLE begin name");
      this.setPreviousStatement(true);
      this.setNextStatement(true);
      this.setColour(230);
      this.setTooltip("Start BLE Notify once in setup. The first device name is used.");
      this.setHelpUrl("");
    }
  };

  Blockly.Blocks["ble_notify_send"] = {
    init: function() {
      this.appendValueInput("DATA").setCheck(["String", "Number"]).appendField("BLE notify");
      this.setPreviousStatement(true);
      this.setNextStatement(true);
      this.setColour(230);
      this.setTooltip("Send text or a number to a connected client with notifications enabled. Long data is split into 20-byte packets.");
      this.setHelpUrl("");
    }
  };

  Blockly.Blocks["ble_notify_connected"] = {
    init: function() {
      this.appendDummyInput().appendField("BLE connected");
      this.setOutput(true, "Boolean");
      this.setColour(230);
      this.setTooltip("True when a BLE client is connected; the client must also enable notifications to receive data.");
      this.setHelpUrl("");
    }
  };
};
