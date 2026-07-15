
//Block from IKB1 

module.exports = function(Blockly) {

Blockly.JavaScript['WIT_servo'] = function(block) {
  var dropdown_ch = block.getFieldValue('ch');
  var value_angle = Blockly.JavaScript.valueToCode(block, 'angle', Blockly.JavaScript.ORDER_ATOMIC) || 0;
  var code = 'servo(' + dropdown_ch + ', ' + value_angle + ');\n';
  return code;
};

Blockly.JavaScript['WIT_motor_stop'] = function(block) {  
  var code = 'ao();\n';
  return code;
};

Blockly.JavaScript['WIT_motor_forward2'] = function(block) {
  var value_speed1 = Blockly.JavaScript.valueToCode(block, 'speed1', Blockly.JavaScript.ORDER_ATOMIC) || '0';
  var value_speed2 = Blockly.JavaScript.valueToCode(block, 'speed2', Blockly.JavaScript.ORDER_ATOMIC) || '0';
  var code = '';
  code += 'motor(1,  ' + value_speed1 + ');\t';
  code += 'motor(2,  ' + value_speed2 + ');\n';
  return code;
};

Blockly.JavaScript['WIT_cw_to_angle'] = function(block) {
  var value_target_angle = Blockly.JavaScript.valueToCode(block, 'target_angle', Blockly.JavaScript.ORDER_ATOMIC) || '0';
  var code = 'WIT_cw_to_angle(' + value_target_angle + ');\n';
  return code;
};

}
