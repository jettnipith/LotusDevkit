let display = require("./menu/config.group.display");
let neopixel = require("./menu/config.group.neopixel");
let buzzer = require("./menu/config.group.buzzer");
// let common = require("./menu/config.group.common");
let gpio = require("./menu/config.group.gpio");
let iot = require("./menu/config.group.iot");
let sdcard = require("./menu/config.group.sdcard");
const dirIcon = Vue.prototype.$global.board.board_info.dir; 
module.exports = {
          
		  
  blocks: [

    display,
	{
            name : 'Module',
            color : '230',
			icon: `file:///${dirIcon}/static/icons/lotus.png`,
			blocks : [
				'sw1_press',
                'Knob_status',
                {
                    xml: `<block type="ble_notify_begin">
                        <value name="NAME"><shadow type="basic_string"><field name="VALUE">LotusDevkit</field></shadow></value>
                    </block>`
                },
                {
                    xml: `<block type="ble_notify_send">
                        <value name="DATA"><shadow type="basic_string"><field name="VALUE">Hello BLE</field></shadow></value>
                    </block>`
                },
                'ble_notify_connected',
                {
                    xml: `<block type="module_integer_to_string">
                        <value name="VALUE"><shadow type="math_number"><field name="NUM">0</field></shadow></value>
                    </block>`
                },
                {
                    xml :
                    `<block type="module_map_value">
                        <value name="VALUE">
                            <shadow type="math_number">
                                <field name="NUM">0</field>
                            </shadow>
                        </value>
                        <value name="FROM_LOW">
                            <shadow type="math_number">
                                <field name="NUM">0</field>
                            </shadow>
                        </value>
                        <value name="FROM_HIGH">
                            <shadow type="math_number">
                                <field name="NUM">4095</field>
                            </shadow>
                        </value>
                        <value name="TO_LOW">
                            <shadow type="math_number">
                                <field name="NUM">0</field>
                            </shadow>
                        </value>
                        <value name="TO_HIGH">
                            <shadow type="math_number">
                                <field name="NUM">100</field>
                            </shadow>
                        </value>
                    </block>`
                },
               { 
                    xml : 
                    `<block type="WIT_servo">
                        <value name="ch">
                            <shadow type="math_number">
                                <field name="NUM">1</field>
                            </shadow>
                        </value>
                        <value name="angle">
                            <shadow type="math_number">
                                <field name="NUM">90</field>
                            </shadow>
                        </value>
                    </block>`
                },              

                'WIT_motor_stop',
                {
                    xml :
                    `<block type="WIT_cw_to_angle">
                        <value name="target_angle">
                            <shadow type="math_number">
                                <field name="NUM">90</field>
                            </shadow>
                        </value>
                    </block>`
                },
     { 
                    xml : 
                    `<block type="WIT_motor_forward2">
                        <value name="speed1">
                            <shadow type="math_number">
                                <field name="NUM">50</field>
                            </shadow>
                        </value>
                        <value name="speed2">
                            <shadow type="math_number">
                                <field name="NUM">50</field>
                            </shadow>
                        </value>
                    </block>`
                },
 {
      xml:
        `<block type="music_buzzer_frequency">
                        <value name="FREQUENCY">    
                            <shadow type="math_number">
                                <field name="NUM">262</field>
                            </shadow>
                        </value>
                        <value name="DURATION">                    
                            <shadow type="math_number">
                                <field name="NUM">500</field>
                            </shadow>
                        </value>
                    </block>`
    },
{
          xml:
            `<block type="music_play_notes">
                        <value name="note">                    
                            <block type="music_notes">
                                <field name="notes">C4,B4,E4</field>
                            </block>
                        </value>
                    </block>`
    },	
 
	'music_song_mario_underworld',
    'music_song_jingle_bell',
//	'WIT_beep',
 			
            ]
        },
	
		gpio,
		{
		  override : true,
		  name: "Time",
		  index: 50,
		  color: "230",
		  icon: "/static/icons/icons8_Story_Time_96px.png",
		  blocks: [
			  {
				  xml:
					  `<block type="time_delay">
							<value name="delay">
								<shadow type="math_number">
									<field name="NUM">1000</field>
								</shadow>
							</value>
						</block>`
			  },
			  {
				  xml:
					  `<block type="time_delay_microsec">
							<value name="delay">
								<shadow type="math_number">
									<field name="NUM">1000</field>
								</shadow>
							</value>
						</block>`
			  },
			  "time_millis",
			  "time_micros"
		  ]
	  },
  ],
};
