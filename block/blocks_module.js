module.exports = function(Blockly) {
  "use strict";

  Blockly.Blocks["module_integer_to_string"] = {
    init: function() {
      this.appendValueInput("VALUE")
        .setCheck("Number")
        .appendField("integer to string");
      this.setInputsInline(true);
      this.setOutput(true, "String");
      this.setColour(230);
      this.setTooltip("Convert a signed 32-bit integer to decimal text. Fractional digits are discarded toward zero.");
      this.setHelpUrl("");
    }
  };

  Blockly.Blocks["module_map_value"] = {
    init: function() {
      this.appendValueInput("VALUE")
        .setCheck("Number")
        .appendField("map value");
      this.appendValueInput("FROM_LOW")
        .setCheck("Number")
        .appendField("from low");
      this.appendValueInput("FROM_HIGH")
        .setCheck("Number")
        .appendField("from high");
      this.appendValueInput("TO_LOW")
        .setCheck("Number")
        .appendField("to low");
      this.appendValueInput("TO_HIGH")
        .setCheck("Number")
        .appendField("to high");
      this.setInputsInline(true);
      this.setOutput(true, "Number");
      this.setColour(230);
      this.setTooltip("Map a number from one range to another.");
      this.setHelpUrl("https://docs.arduino.cc/language-reference/en/functions/math/map/");
    }
  };
};
