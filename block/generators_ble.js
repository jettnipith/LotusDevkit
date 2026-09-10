module.exports = function(Blockly) {
  "use strict";

  // KBIDE extracts EXTINC sections even from value-block expressions.
  const include = '#EXTINC\n#include "LotusBLENotify.h"\n#END\n';

  Blockly.JavaScript["ble_notify_begin"] = function(block) {
    const name = Blockly.JavaScript.valueToCode(block, "NAME", Blockly.JavaScript.ORDER_NONE) || '"LotusDevkit"';
    return include + `LotusBLENotify::begin(String(${name}));\n`;
  };

  Blockly.JavaScript["ble_notify_send"] = function(block) {
    const data = Blockly.JavaScript.valueToCode(block, "DATA", Blockly.JavaScript.ORDER_NONE) || '""';
    return include + `LotusBLENotify::notify(String(${data}));\n`;
  };

  Blockly.JavaScript["ble_notify_connected"] = function() {
    return [include + "LotusBLENotify::isConnected()", Blockly.JavaScript.ORDER_ATOMIC];
  };
};
