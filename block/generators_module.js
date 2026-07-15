module.exports = function(Blockly) {
  "use strict";

  Blockly.JavaScript["module_map_value"] = function(block) {
    const order = Blockly.JavaScript.ORDER_ATOMIC;
    const value = Blockly.JavaScript.valueToCode(block, "VALUE", order) || "0";
    const fromLow = Blockly.JavaScript.valueToCode(block, "FROM_LOW", order) || "0";
    const fromHigh = Blockly.JavaScript.valueToCode(block, "FROM_HIGH", order) || "100";
    const toLow = Blockly.JavaScript.valueToCode(block, "TO_LOW", order) || "0";
    const toHigh = Blockly.JavaScript.valueToCode(block, "TO_HIGH", order) || "100";

    const code = `map(${value}, ${fromLow}, ${fromHigh}, ${toLow}, ${toHigh})`;
    return [code, Blockly.JavaScript.ORDER_ATOMIC];
  };
};
