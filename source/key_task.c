#include "tnsos_timer.h"
#include "app_timer.h"
#include "key_task.h"
#include "moto_task.h"
#include <string.h>
machine_status_Type machine_status = {MI_NET_FAIL,0,{0,0,0,0,0,0,0,0,0,0,0,0,MI_CONFIG,0},{0,0,0,0,0,0,0,0,0,0,0,0,MI_CONFIG,0}};
uint32_t	burn_in_time = 0;
uint16_t	pairing_time = 0;
uint8_t  yuzhu_en = 0;
uint8_t 	run_lock = 0;
remote_Type remote_data;

Beep_Type beep_buf;
void SpeakSendReport(uint8_t cmd);//语音播报音
							
void MiSendModePid(void);//设置mode pid
void MiSendWifiPairing(void);//启动配网
void MiSendNotify(void);//通知

void BeepDrv(Beep_Type * beep_temp)
{
    static uint8_t time_temp = 0;
	static uint8_t intervel_temp = 0;//周期间隔
	if((beep_temp->beep_num_h == 15) && (beep_temp->beep_num_l == 15))//持续长鸣
	{
		if(intervel_temp >= beep_temp->beep_short)
		{
			if(time_temp++ >= (BEEP_LONG_T+BEEP_LONG_T))
			{
				time_temp = 0;
				intervel_temp = 0;
			}
		}
		else
		{
			if(time_temp++ < BEEP_SHORT_T)
			{
				BEEP_ON();
			}
			else
			{
				BEEP_OFF();
			}
			if(time_temp >= (BEEP_SHORT_T+BEEP_SHORT_T))
			{
				time_temp = 0;
				intervel_temp++;
			}
		}
	}
	else if((beep_temp->beep_num_l == 0) && (beep_temp->beep_num_h > 0))//先长鸣，再短鸣
	{
		if(intervel_temp < beep_temp->beep_long)
		{
			if(time_temp++ < BEEP_LONG_T)
			{
				BEEP_ON();
			}
			else
			{
				BEEP_OFF();
			}
			if(time_temp >= (BEEP_LONG_T+BEEP_LONG_T))
			{
				time_temp = 0;
				intervel_temp++;
			}
		}
		else if(intervel_temp < (beep_temp->beep_long + beep_temp->beep_short))
		{
			if(time_temp++ < BEEP_SHORT_T)
			{
				BEEP_ON();
			}
			else
			{
				BEEP_OFF();
			}
			if(time_temp >= (BEEP_SHORT_T+BEEP_SHORT_T))
			{
				time_temp = 0;
				intervel_temp++;
			}
		}
		else//蜂鸣一个周期结束
		{
			if(beep_temp->beep_num_h > 0)
			{
				beep_temp->beep_num_h--;
			}
			time_temp = 0;
			intervel_temp = 0;
		}
	}
    else if((beep_temp->beep_num_h == 0) && (beep_temp->beep_num_l > 0))//先短鸣，再长鸣
	{
		if(intervel_temp < beep_temp->beep_short)
		{
			if(time_temp++ < BEEP_SHORT_T)
			{
				BEEP_ON();
			}
			else
			{
				BEEP_OFF();
			}
			if(time_temp >= (BEEP_SHORT_T+BEEP_SHORT_T))
			{
				time_temp = 0;
				intervel_temp++;
			}
		}
		else if(intervel_temp < (beep_temp->beep_long + beep_temp->beep_short))
		{
			if(time_temp++ < BEEP_LONG_T)
			{
				BEEP_ON();
			}
			else
			{
				BEEP_OFF();
			}
			if(time_temp >= (BEEP_LONG_T+BEEP_LONG_T))
			{
				time_temp = 0;
				intervel_temp++;
			}
		}
		else//蜂鸣一个周期结束
		{
			if(beep_temp->beep_num_l > 0)
			{
				beep_temp->beep_num_l--;
			}
			time_temp = 0;
			intervel_temp = 0;
		}
	}
	else
	{
		BEEP_OFF();
		time_temp = 0;
		intervel_temp = 0;
	}
}
static uint8_t yuzu_flg = 0;
void YuzuHandler(uint8_t nState)
{
	switch (nState)
	{
	case (KEY_ATT_SHORT_START ):
		run_lock = 1;
		beep_buf.beep_num_h = 0;      //蜂鸣周期1
		beep_buf.beep_num_l = 1;      //蜂鸣周期1
		beep_buf.beep_short = 1;	  //蜂鸣周期内短鸣一次
		beep_buf.beep_long  = 0;	  //蜂鸣周期内长鸣0次
		if(moto_control_data.location[MOTO_N_1] <= (MIN_LOCATION_C+SPRINGBACK_LOCATION_C))
		{
			pairing_time = 0;
			
		}
		if(moto_control_data.moto1_status[MOTO_N_1] == STATUS_DOWN)//当前是在上升状态,抬杆收回
		{
			if(moto_control_data.location[MOTO_N_1] > (SPRINGBACK_LOCATION_C_DRV + MIN_LOCATION_C_DRV))
			{
				moto_control_data.moto_control[MOTO_N_1] = moto_control_data.location[MOTO_N_1] - SPRINGBACK_LOCATION_C_DRV;
			}
			else
			{
				moto_control_data.moto_control[MOTO_N_1] = MIN_LOCATION_C_DRV;
			}
			SpeakSendReport(REPORT_AIRER_YUZHU);
			yuzu_flg = 1;
		}
		else if(moto_control_data.moto1_status[MOTO_N_1] == STATUS_UP)//当前是在停止状态,抬杆收回
		{
			moto_control_data.moto_control[MOTO_N_1] = MOTO_STOP;
			SpeakSendReport(REPORT_AIRER_YUZHU);
			yuzu_flg = 1;
		}
		break;
	case (KEY_ATT_SHORT_LOOSE):
		run_lock = 0;
		if(yuzu_flg == 0)
		{
			if(yuzhu_en)
			{
				if(moto_control_data.moto1_status[MOTO_N_1] == STATUS_STOP)//当前是在停止状态,抬杆收回
				{
					moto_control_data.moto_control[MOTO_N_1] = MOTO_MIN_LOCATION;
				}
			}
		}
		yuzu_flg = 0;
		break;
	case (KEY_ATT_LONG_3S ):
        
		break;
    case (KEY_ATT_LONG_3S_LOOSE):
		run_lock = 0;
		if(yuzu_flg == 0)
		{
			if(yuzhu_en)
			{
				if(moto_control_data.moto1_status[MOTO_N_1] == STATUS_STOP)//当前是在停止状态,抬杆收回
				{
					moto_control_data.moto_control[MOTO_N_1] = MOTO_MIN_LOCATION;
				}
			}
		}
		yuzu_flg = 0;
        break;
	case (KEY_ATT_LONG_START ):
		break;
	case (KEY_ATT_LONG_LOOSE ):
		run_lock = 0;
		if(yuzu_flg == 0)
		{
			if(yuzhu_en)
			{
				if(moto_control_data.moto1_status[MOTO_N_1] == STATUS_STOP)//当前是在停止状态,抬杆收回
				{
					moto_control_data.moto_control[MOTO_N_1] = MOTO_MIN_LOCATION;
				}
			}
		}
		yuzu_flg = 0;
		break;
	}
}
//-----------------------------------------------------------------------------/
//名	称:TNsosTaskEvent_t KeyProcessTask(TNsosTaskEvent_t events)
//描	述:按键处理函数10ms调用一次
//输入参数:无
//输出参数:无
//-----------------------------------------------------------------------------/
TNsosTaskEvent_t KeyProcessTask(TNsosTaskEvent_t events)
{
	//static uint8_t	test_num;
	static uint8_t  reset_flg = 0;
	static uint8_t  last_machine_location = 0x80;
	static uint16_t timing[3];
	static uint8_t  send_delay = 0;
	static uint8_t  auto_run_flg = 0;
	static uint8_t	key_delay = 0;
	static uint8_t 	cmd_delay = 0;
	static key_Type key_temp = {0,0};
	static uint16_t	auto_run_time = 0;
	static uint8_t  auto_run_index = 0;
	static uint8_t  app_send_enflg = 0;
	static uint8_t  location_save_time = 0;
	static uint8_t  yuzhu_num = 0;//计算开关遇阻按键次数的
	static uint8_t  yuzhu_time = 0;//计算开关遇阻按键间隔时间 1S以内
	
//	static uint16_t  test_t = 0;
	uint32_t control_temp;
	uint32_t timing_set_temp = 0;
	uint16_t info_len = 0;
	uint8_t i,j;
	uint16_t key_n = 0;
	if (events & SOS_EVENT_KEY_PROCESS)
	{
		
		if(yuzhu_time>0)
		{
			yuzhu_time--;
		}
		else
		{
			yuzhu_num = 0;
		}
//********语音控制 ********************
		if(receive_flg)
		{
			receive_flg = 0;
			for(i=0;i<10;i++)
			{
				if((vtemp[i] == SPEAK_HEADER1) && (vtemp[i+1] == SPEAK_HEADER2))
				{
					switch(BUF_SPEAK_CMD)
					{
						case SPEAK_CMD_ASK:
							
						break;
						case SPEAK_CMD_LIGHTING_ON:
							device_control.led_level = 600;//60%亮度
							SpeakSendReport(REPORT_LIGHTING_ON);
						break;
						case SPEAK_CMD_LIGHTING_OFF:
							device_control.led_level = 0;//1%亮度
							SpeakSendReport(REPORT_LIGHTING_OFF);
						break;
						case SPEAK_CMD_FAN_ON:
							device_control.fan_control = 1;
							device_control.heat_control = 0;
							machine_status.device.timing &= (~0x00ff0000);
							timing_set_temp = FAN_MAX_TIMING;
							timing_set_temp = timing_set_temp<<8;
							machine_status.device.timing &= (~0x0000ff00);
							machine_status.device.timing |= timing_set_temp;
							SpeakSendReport(REPORT_FAN_ON);
						break;
						case SPEAK_CMD_FAN_OFF:
							device_control.fan_control = 0;
							machine_status.device.timing &= (~0x0000ff00);
							SpeakSendReport(REPORT_FAN_OFF);
						break;
						case SPEAK_CMD_HEAT_ON:
							device_control.heat_control = 1;
							device_control.fan_control = 0;
							machine_status.device.timing &= (~0x0000ff00);
							timing_set_temp = HEAT_MAX_TIMING;
							timing_set_temp = timing_set_temp<<16;
							machine_status.device.timing &= (~0x00ff0000);
							machine_status.device.timing |= timing_set_temp;
							SpeakSendReport(REPORT_HEAT_ON);
						break;
						case SPEAK_CMD_HEAT_OFF:
							device_control.heat_control = 0;
							machine_status.device.timing &= (~0x00ff0000);
							SpeakSendReport(REPORT_HEAT_OFF);
						break;
						case SPEAK_CMD_STZN_ON:
							device_control.stzn_control = 1;
							timing_set_temp = STZN_MAX_TIMING;
							timing_set_temp = timing_set_temp;
							machine_status.device.timing &= (~0x000000ff);
							machine_status.device.timing |= timing_set_temp;
							SpeakSendReport(REPORT_STZN_ON);
						break;
						case SPEAK_CMD_STZN_OFF:
							device_control.stzn_control = 0;
							machine_status.device.timing &= (~0x000000ff);
							SpeakSendReport(REPORT_STZN_OFF);
						break;
						case SPEAK_CMD_AIRER_UP:
							if(run_lock == 0)
							{
								if(moto_control_data.machine_locatione[MOTO_N_1] == MACHINE_LC_MIN)
								{
									SpeakSendReport(REPORT_AIRER_ORIGIN);
								}
								else
								{
									moto_control_data.moto_control[MOTO_N_1] = MOTO_MIN_LOCATION;
									SpeakSendReport(REPORT_AIRER_UP);
								}
							}
						break;
						case SPEAK_CMD_AIRER_STOP:
							moto_control_data.moto_control[MOTO_N_1] = MOTO_STOP;
							SpeakSendReport(REPORT_AIRER_STOP);
						break;
						case SPEAK_CMD_AIRER_DOWN:
							if(run_lock == 0)
							{
								if(moto_control_data.machine_locatione[MOTO_N_1] == MACHINE_LC_MAX)
								{
									SpeakSendReport(REPORT_AIRER_MAX);
								}
								else
								{
									moto_control_data.moto_control[MOTO_N_1] = MOTO_MAX_LOCATION;
									SpeakSendReport(REPORT_AIRER_DOWN);
								}
							}
						break;
						case SPEAK_CMD_AIRER_ALL_STOP:
							device_control.heat_control = 0;
							device_control.fan_control = 0;
							device_control.stzn_control = 0;
							device_control.led_level = 0;
							machine_status.device.timing = 0;
							SpeakSendReport(REPORT_AIRER_ALL_STOP);
						break;
						case SPEAK_CMD_AIRER1_UP:
							
						break;
						case SPEAK_CMD_AIRER1_DOWN:
							
						break;
						case SPEAK_CMD_AIRER1_STOP:
							
						break;
						case SPEAK_CMD_AIRER2_UP:
							
						break;
						case SPEAK_CMD_AIRER2_DOWN:
							
						break;
						case SPEAK_CMD_AIRER2_STOP:
							
						break;
						case SPEAK_CMD_AIRER_ORIGIN:
							if(run_lock == 0)
							{
								moto_control_data.moto_control[MOTO_N_1] = MOTO_HIDE_LOCATION;
								SpeakSendReport(REPORT_AIRER_ORIGIN);
							}
						break;
						case SPEAK_CMD_MIN_STROKE:
							
						break;
						case SPEAK_CMD_MAX_STROKE:
							
						break;
						case SPEAK_CMD_LUMIN_UP:
							if(device_control.led_level < 800)
							{
								device_control.led_level += 200;
							}
							else
							{
								device_control.led_level = 1000;
							}
							SpeakSendReport(REPORT_LIGHTING_UP);
						break;
						case SPEAK_CMD_LUMIN_DOWN:
							if(device_control.led_level > 200)
							{
								device_control.led_level -= 200;
							}
							else
							{
								device_control.led_level = 0;
							}
							SpeakSendReport(REPORT_LIGHTING_DOWN);
						break;
					}
				}
			}
			
		}
		if(last_machine_location == 0x80)
		{
			last_machine_location = moto_control_data.machine_locatione[MOTO_N_1];
		}
		if(last_machine_location != moto_control_data.machine_locatione[MOTO_N_1])
		{
			last_machine_location = moto_control_data.machine_locatione[MOTO_N_1];
			if(moto_control_data.machine_locatione[MOTO_N_1] == MACHINE_LC_MIN)
			{
				SpeakSendReport(REPORT_AIRER_ORIGIN);
			}
			if(moto_control_data.machine_locatione[MOTO_N_1] == MACHINE_LC_MAX)
			{
				SpeakSendReport(REPORT_AIRER_MAX);
			}
		}
//********APP控制**********************
		if(receive2_flg)
		{
			receive2_flg = 0;
			for(i=0;i<10;i++)
			{
				if((vtemp2[i] == MI_HEADER1) && (vtemp2[i+1] == MI_HEADER2))
				{
					switch(BUF_MI_CMD)//CMD
					{
						case MI_CMD_READY://模块启动完成
							
						break;
						case MI_CMD_RX_ATT://属性数据
							info_len = BUF_MI_LEN_H;
							info_len = info_len<<8;
							info_len += BUF_MI_LEN_L;
							for(i=0;i<info_len;)
							{
								switch(vtemp2[5+i])//SIID
								{
									case 2:
										switch(vtemp2[6+i])//PIID
										{
											case 2://DP002  晾衣架动作
												control_temp = vtemp2[8+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[9+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[10+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[11+i];
												i += 7;
												switch(control_temp)
												{
#if(MACHINE_MODE==2)	//双杆
													case MI_CONT_ALL_UP:
														
													break;
													case MI_CONT_ALL_STOP:
														
													break;
													case MI_CONT_ALL_DOWN:
														
													break;
													case MI_CONT_ALL_UP_DOWN:
														
													break;
#endif
#if(MACHINE_MODE==2)	//双杆
													case MI_CONT_1_UP:
#else
													case MI_CONT_UP:
#endif	
														if(run_lock == 0)
														{
															moto_control_data.moto_control[MOTO_N_1] = MOTO_MIN_LOCATION;
														}
													break;
#if(MACHINE_MODE==2)	//双杆
													case MI_CONT_1_STOP:
#else
													case MI_CONT_STOP:
#endif
														moto_control_data.moto_control[MOTO_N_1] = MOTO_STOP;
													break;
#if(MACHINE_MODE==2)	//双杆
													case MI_CONT_1_DOWN:
#else
													case MI_CONT_DOWN:
#endif
														if(run_lock == 0)
														{
															moto_control_data.moto_control[MOTO_N_1] = MOTO_MAX_LOCATION;
														}
													break;
#if(MACHINE_MODE==2)	//双杆
													case MI_CONT_1_UP_DOWN:
#else
													case MI_CONT_UP_DOWN:
#endif
														if(run_lock == 0)
														{
															if(moto_control_data.last_control[MOTO_N_1] == STATUS_DOWN)
															{
																moto_control_data.moto_control[MOTO_N_1] = MOTO_MIN_LOCATION;
															}
															else if(moto_control_data.last_control[MOTO_N_1] == STATUS_UP)
															{
																moto_control_data.moto_control[MOTO_N_1] = MOTO_MAX_LOCATION;
															}
														}
													break;
#if(MACHINE_MODE==2)	//双杆
													case MI_CONT_2_UP:
														
													break;
													case MI_CONT_2_STOP:
														
													break;
													case MI_CONT_2_DOWN:
														
													break;
													case MI_CONT_2_UP_DOWN:
														
													break;
#endif
													case MI_CONT_POWOFF:
														device_control.led_level = 0;//0%亮度
														device_control.heat_control = 0;
														machine_status.device.timing &= (~0x00ff0000);
														device_control.fan_control = 0;
														machine_status.device.timing &= (~0x0000ff00);
														device_control.stzn_control = 0;
														machine_status.device.timing &= (~0x000000ff);
													break;
													case MI_CONT_PAIRING:
														
													break;
													case MI_CONT_CLEAN:
														
													break;
												}
											break;
											case 3:
												control_temp = vtemp2[8+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[9+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[10+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[11+i];
												i += 7;
#if(MACHINE_MODE==2)	//双杆//DP003 总控升降位置
											
#else					//单杆//DP003 升降位置	
												if(run_lock == 0)
												{
													moto_control_data.moto_control[MOTO_N_1] = MIN_LOCATION_C_DRV + 63*control_temp;
												}
#endif
											break;
											case 4://DP004 干燥模式
												control_temp = vtemp2[8+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[9+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[10+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[11+i];
												i += 7;
												switch(control_temp)
												{
													case 0: 
														device_control.heat_control = 0;
														machine_status.device.timing &= (~0x00ff0000);
														device_control.fan_control = 0;
														machine_status.device.timing &= (~0x0000ff00);
													break;
													case 1:
														device_control.fan_control = 1;
														device_control.heat_control = 0;
														machine_status.device.timing &= (~0x00ff0000);
														timing_set_temp = FAN_MAX_TIMING;
														timing_set_temp = timing_set_temp<<8;
														machine_status.device.timing &= (~0x0000ff00);
														machine_status.device.timing |= timing_set_temp;
													break;
													case 2:
														device_control.heat_control = 1;
														device_control.fan_control = 0;
														machine_status.device.timing &= (~0x0000ff00);
														timing_set_temp = HEAT_MAX_TIMING;
														timing_set_temp = timing_set_temp<<16;
														machine_status.device.timing &= (~0x00ff0000);
														machine_status.device.timing |= timing_set_temp;
													break;
												}
											break;
#if(MACHINE_MODE==1)	//单杆
											case 5:
												if(vtemp2[8+i] == 0)
												{
													device_control.stzn_control = 0;
													machine_status.device.timing &= (~0x000000ff);

												}
												else
												{
													device_control.stzn_control = 1;
													timing_set_temp = STZN_MAX_TIMING;
													timing_set_temp = timing_set_temp;
													machine_status.device.timing &= (~0x000000ff);
													machine_status.device.timing |= timing_set_temp;
												}
												i += 4;
											break;
#endif
										}
									break;
									case 3:
										switch(vtemp2[6+i])
										{
											case 1:// DP010 照明 
												if(vtemp2[8+i] == 0)
												{
													device_control.led_level = 0;//0%亮度  
												}
												else
												{
													device_control.led_level = 600;//60%亮度
												}
												i += 4;
											break;
											case 2:// DP011 亮度
												control_temp = vtemp2[8+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[9+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[10+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[11+i];
												i += 7;
												device_control.led_level = control_temp*10;
												if(device_control.led_level == 10)//最低为1%
												{
													device_control.led_level = 0;
												}
											break;
										}
									break;
									case 4:
										switch(vtemp2[6+i])
										{
											case 1:
												control_temp = vtemp2[8+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[9+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[10+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[11+i];
												i += 7;
#if(MACHINE_MODE==2)	//双杆 //DP004 晾杆1位置
												moto_control_data.moto_control[MOTO_N_1] = MIN_LOCATION_C_DRV + 63*control_temp;
#else					//单杆 DP009 晾杆1 自定义位置	
												machine_status.device.custom_location_1 = control_temp;										
#endif
											break;
											case 2:
												control_temp = vtemp2[8+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[9+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[10+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[11+i];
												i += 7;
#if(MACHINE_MODE==2)	//双杆//DP005 晾杆2位置	
										
												
#endif
											break;
#if(MACHINE_MODE==2)	//双杆//DP012 晾杆1 自定义位置
											case 4:
												control_temp = vtemp2[8+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[9+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[10+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[11+i];
												i += 7;
												machine_status.device.custom_location_1 = control_temp;									
											break;
											case 5://DP013 晾杆2 自定义位置
												control_temp = vtemp2[8+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[9+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[10+i];
												control_temp = control_temp<<8;
												control_temp += vtemp2[11+i];
												i += 7;
												machine_status.device.custom_location_2 = control_temp;
											break;

											case 8://DP016 消毒
												if(vtemp2[8+i] == 0)
												{
													device_control.stzn_control = 0;
													machine_status.device.timing &= (~0xff000000);

												}
												else
												{
													device_control.stzn_control = 1;
													timing_set_temp = STZN_MAX_TIMING;
													timing_set_temp = timing_set_temp<<24;
													machine_status.device.timing &= (~0xff000000);
													machine_status.device.timing |= timing_set_temp;
												}
												i += 4;
											break;
#endif
										}
									break;
								}
							}
							machine_status.net_status = vtemp2[i+6];
						break;
						case MI_CMD_WIFI://模块告知MCU 当前的WIFI状态
							machine_status.net_status = vtemp2[i+5];
							if(machine_status.net_status == MI_NET_OK)
							{
								machine_status.mode_start = 1;
							}
							
						break;
						case MI_CMD_QUERY://模块查询
							MiSendModePid();
						break;
						case MI_CMD_TEST://模块触发产测
							
						break;
					}
				}
			}
		}
//*********************************************
		if(pairing_time < PAIRING_TIME_MAX)
		{
			pairing_time++;
		}
		if(auto_run_flg)
		{
			burn_in_time++;
			if(burn_in_time == 1000)
			{
				device_control.led_level = MAX_PWM_DRV;
				device_control.fan_control = 1;
				device_control.heat_control = 1;
				device_control.stzn_control = 1;
			}
			if(burn_in_time == (720000 + 1000))
			{
				device_control.led_level = 0;
				device_control.fan_control = 0;
				device_control.heat_control = 0;
				device_control.stzn_control = 0;
			}
			if(burn_in_time >= (720000*2))
			{
				burn_in_time = 0;
			}
			switch(auto_run_index)
			{
				case 0:
					moto_control_data.moto_control[MOTO_N_1] = MOTO_MAX_LOCATION;
					auto_run_index = 1;
					auto_run_time = AUTO_DELAY_TIME;
				break;
				case 1:
					if(moto_control_data.moto1_status[MOTO_N_1] == STATUS_STOP)//到上限位
					{
						if(auto_run_time > 0)
						{
							auto_run_time--;
						}
						else
						{
							moto_control_data.moto_control[MOTO_N_1] = MOTO_MIN_LOCATION;
							auto_run_index = 2;
							auto_run_time = AUTO_TIME;
						}
					}
				break;
				case 2:
					if(moto_control_data.moto1_status[MOTO_N_1] == STATUS_STOP)//到上限位
					{
						if(auto_run_time > 0)
						{
							auto_run_time--;
						}
						else
						{
							moto_control_data.moto_control[MOTO_N_1] = MOTO_MAX_LOCATION;
							auto_run_index = 1;
							auto_run_time = AUTO_DELAY_TIME;
						}
					}
				break;
			}
			
		}
		if(KEY() == 0)
        {
            key_n |= KEY_YUZU_NUM;
        }
        ScanKey(key_n,&key_temp);
		switch (key_temp.key_num)
        {
            case KEY_YUZU_NUM:
                YuzuHandler(key_temp.key_att);
                break;
            default:
                ////NullKeyHandler(key_temp.key_att);
                break;
        }
		if(remote_data.pairing_flg)//配对完成
		{
			remote_data.pairing_flg = 0;
			beep_buf.beep_num_h = 1;      //蜂鸣周期1
			beep_buf.beep_num_l = 0;      //蜂鸣周期1
			beep_buf.beep_short = 1;	  //一长一短
			beep_buf.beep_long  = 1;	  //
			FLASH_Unlock();
			/* Erase */
			if (FLASH_EOP != FLASH_One_Page_Erase(ADDERS_FLASH))
			{
			}
			if (FLASH_EOP != FLASH_Word_Program(ADDERS_FLASH, remote_data.addr_n.add_word))
			{
			}
			FLASH_Lock();
		}
		if(moto_control_data.moto_control[MOTO_N_1] == MOTO_STOP)//电机停止
		{
			if(moto_control_data.location[MOTO_N_1] != moto_control_data.last_location[MOTO_N_1])
			{
				if(location_save_time++ > LOCATION_SAVE_TIME)
				{
					location_save_time = 0;
					moto_control_data.last_location[MOTO_N_1] = moto_control_data.location[MOTO_N_1];
					FLASH_Unlock();
					/* Erase */
					if (FLASH_EOP != FLASH_One_Page_Erase(LOCATION_FLASH))
					{
					}
					if (FLASH_EOP != FLASH_Word_Program(LOCATION_FLASH, (uint32_t)moto_control_data.last_location[MOTO_N_1]))
					{
					}
					FLASH_Lock();
				}
			}
		}
		else
		{
			location_save_time = 0;
		}
		if(remote_data.new_cmd_flg)
		{
			remote_data.new_cmd_flg = 0;
			
			if(cmd_delay == CMD_DELAY_T)//有松开按键的超时到达
			{
				switch(remote_data.rf_cmd)
				{
#if(MACHINE_MODE==1)	//单杆
					case CMD_POWE_OFF:
						device_control.heat_control = 0;
						device_control.fan_control = 0;
						device_control.stzn_control = 0;
						device_control.led_level = 0;
						machine_status.device.timing = 0;
						moto_control_data.moto_control[MOTO_N_1] = MOTO_STOP;
						beep_buf.beep_num_h = 1;      //蜂鸣周期1
						beep_buf.beep_num_l = 0;      //蜂鸣周期1
						beep_buf.beep_short = 1;	  //一短
						beep_buf.beep_long  = 0;	  //
					break;
					case CMD_UP1:
						if(run_lock == 0)
						{
							if(reset_flg == 1)//进入复位状态
							{
								reset_flg = 0;
								moto_control_data.moto_reset_flg[MOTO_N_1] = 0;
								moto_control_data.moto_control[MOTO_N_1] = MOTO_RESET_LOCATION;
								beep_buf.beep_num_h = 15;      //蜂鸣周期1
								beep_buf.beep_num_l = 15;      //蜂鸣周期1
								beep_buf.beep_short = 4;	  //4短
								beep_buf.beep_long  = 0;	  //
							}
							else
							{
								if(moto_control_data.location[MOTO_N_1] <= (MIN_LOCATION_C + (HIDE_LOCATION_C*5)))//到达上限位，判断5次触发开关轻抬功能。
								{
									yuzhu_num++;
									if(yuzhu_num >= 5)//
									{
										if(yuzhu_en != 0)
										{
											yuzhu_en = 0;
											beep_buf.beep_num_h = 1;      //蜂鸣周期1
											beep_buf.beep_num_l = 0;      //蜂鸣周期1
											beep_buf.beep_short = 2;	  //蜂鸣周期内短鸣一次
											beep_buf.beep_long  = 1;	  //蜂鸣周期内长鸣0次
										}
										else
										{
											yuzhu_en = 1;
											beep_buf.beep_num_h = 1;      //蜂鸣周期1
											beep_buf.beep_num_l = 0;      //蜂鸣周期1
											beep_buf.beep_short = 1;	  //蜂鸣周期内短鸣一次
											beep_buf.beep_long  = 2;	  //蜂鸣周期内长鸣0次
										}
									}
	//								else
	//								{
	//									beep_buf.beep_num_h = 1;      //蜂鸣周期1
	//									beep_buf.beep_num_l = 0;      //蜂鸣周期1
	//									beep_buf.beep_short = 2;	  //一短
	//									beep_buf.beep_long  = 0;	  //
	//								}
									yuzhu_time = 150;//1.5S
								}
								else
								{
									beep_buf.beep_num_h = 1;      //蜂鸣周期1
									beep_buf.beep_num_l = 0;      //蜂鸣周期1
									beep_buf.beep_short = 1;	  //一短
									beep_buf.beep_long  = 0;	  //
									if(moto_control_data.moto_control[MOTO_N_1] != MOTO_STOP)
									{
										moto_control_data.moto_control[MOTO_N_1] = MOTO_STOP;
									}
									else
									{
										moto_control_data.moto_control[MOTO_N_1] = MOTO_MIN_LOCATION;
									}
								}
							}
						}
					break;
					case CMD_DOWN1:
						if(run_lock == 0)
						{
							reset_flg = 0;
							if(moto_control_data.moto_control[MOTO_N_1] != MOTO_STOP)
							{
								moto_control_data.moto_control[MOTO_N_1] = MOTO_STOP;
							}
							else
							{
								moto_control_data.moto_control[MOTO_N_1] = MOTO_MAX_LOCATION;
							}
							beep_buf.beep_num_h = 1;      //蜂鸣周期1
							beep_buf.beep_num_l = 0;      //蜂鸣周期1
							beep_buf.beep_short = 1;	  //一短
							beep_buf.beep_long  = 0;	  //
						}
					break;
					case CMD_STOP1:
						reset_flg = 0;
						moto_control_data.moto_control[MOTO_N_1] = MOTO_STOP;
						beep_buf.beep_num_h = 1;      //蜂鸣周期1
						beep_buf.beep_num_l = 0;      //蜂鸣周期1
						beep_buf.beep_short = 1;	  //一短
						beep_buf.beep_long  = 0;	  //
					break;
					case CMD_HEAT:
						if(device_control.heat_control == 1)
						{
							device_control.heat_control = 0;
							machine_status.device.timing &= (~0x00ff0000);
						}
						else
						{
							device_control.heat_control = 1;
							device_control.fan_control = 0;
							machine_status.device.timing &= (~0x0000ff00);
							timing_set_temp = HEAT_MAX_TIMING;
							timing_set_temp = timing_set_temp<<16;
							machine_status.device.timing &= (~0x00ff0000);
							machine_status.device.timing |= timing_set_temp;
						}
						beep_buf.beep_num_h = 1;      //蜂鸣周期1
						beep_buf.beep_num_l = 0;      //蜂鸣周期1
						beep_buf.beep_short = 1;	  //一短
						beep_buf.beep_long  = 0;	  //
					break;
					case CMD_FAN:
						if(device_control.fan_control == 1)
						{
							device_control.fan_control = 0;
							machine_status.device.timing &= (~0x0000ff00);
						}
						else
						{
							device_control.fan_control = 1;
							device_control.heat_control = 0;
							machine_status.device.timing &= (~0x00ff0000);
							timing_set_temp = FAN_MAX_TIMING;
							timing_set_temp = timing_set_temp<<8;
							machine_status.device.timing &= (~0x0000ff00);
							machine_status.device.timing |= timing_set_temp;
						}
						beep_buf.beep_num_h = 1;      //蜂鸣周期1
						beep_buf.beep_num_l = 0;      //蜂鸣周期1
						beep_buf.beep_short = 1;	  //一短
						beep_buf.beep_long  = 0;	  //
					break;
					case CMD_DISINFECT://消毒
						if(device_control.stzn_control == 1)
						{
							device_control.stzn_control = 0;
							machine_status.device.timing &= (~0x000000ff);

						}
						else
						{
							device_control.stzn_control = 1;
							timing_set_temp = STZN_MAX_TIMING;
							timing_set_temp = timing_set_temp;
							machine_status.device.timing &= (~0x000000ff);
							machine_status.device.timing |= timing_set_temp;
						}
						beep_buf.beep_num_h = 1;      //蜂鸣周期1
						beep_buf.beep_num_l = 0;      //蜂鸣周期1
						beep_buf.beep_short = 1;	  //一短
						beep_buf.beep_long  = 0;	  //
					break;
#else
					case CMD_UP1:
						if(moto_control_data.moto_control[MOTO_N_1] != MOTO_STOP)
						{
							moto_control_data.moto_control[MOTO_N_1] = MOTO_STOP;
						}
						else
						{
							moto_control_data.moto_control[MOTO_N_1] = MOTO_MIN_LOCATION;
						}
						beep_buf.beep_num = 1;      //蜂鸣次数
						beep_buf.beep_interval = 0;//蜂鸣间隔
					break;
					case CMD_DOWN1:
						if(moto_control_data.moto_control[MOTO_N_1] != MOTO_STOP)
						{
							moto_control_data.moto_control[MOTO_N_1] = MOTO_STOP;
						}
						else
						{
							moto_control_data.moto_control[MOTO_N_1] = MOTO_MAX_LOCATION;
						}
						beep_buf.beep_num = 1;      //蜂鸣次数
						beep_buf.beep_interval = 0;//蜂鸣间隔
					break;
					case CMD_STOP1:
						moto_control_data.moto_control[MOTO_N_1] = MOTO_STOP;
						beep_buf.beep_num = 1;      //蜂鸣次数
						beep_buf.beep_interval = 0;//蜂鸣间隔
					break;
					case CMD_UP2:
					
					break;
					case CMD_DOWN2:
					
					break;
					case CMD_STOP2:
					
					break;
#endif		
					case CMD_SPEAK://开关语音播报
						
					break;
					
//					case CMD_WIFI_RUN://开始配网
//						reset_flg = 0;
//						MiSendWifiPairing();
//					break;
					case CMD_AUTO:
						if(run_lock == 0)
						{
							reset_flg = 0;
							auto_run_flg = 1;
							beep_buf.beep_num_h = 1;      //蜂鸣周期1
							beep_buf.beep_num_l = 0;      //蜂鸣周期1
							beep_buf.beep_short = 1;	  //一短
							beep_buf.beep_long  = 0;	  //
						}
					break;
					case CMD_LIGHTING:
						reset_flg = 0;
						if(device_control.led_level == 0)
						{
							device_control.led_level = 600;//60%亮度
						}
						else
						{
							device_control.led_level = 0;//0%亮度
						}
						beep_buf.beep_num_h = 1;      //蜂鸣周期1
						beep_buf.beep_num_l = 0;      //蜂鸣周期1
						beep_buf.beep_short = 1;	  //一短
						beep_buf.beep_long  = 0;	  //
					break;
					
				}
			}
			if(remote_data.rf_cmd == CMD_RESET)
			{
				if(run_lock == 0)
				{
					reset_flg = 1;
					beep_buf.beep_num_h = 0;      //蜂鸣周期1
					beep_buf.beep_num_l = 2;      //蜂鸣周期1
					beep_buf.beep_short = 1;	  //1短1长
					beep_buf.beep_long  = 1;	  //
				}
			}
			if(remote_data.rf_cmd == CMD_TAKE_IN1)
			{
				if(run_lock == 0)
				{
					if(moto_control_data.location[MOTO_N_1] < (MOTO_MIN_LOCATION + (HIDE_LOCATION_C*3)))//在收納位置，触发配网
					{
						MiSendWifiPairing();
						beep_buf.beep_num_h = 1;      //蜂鸣周期1
						beep_buf.beep_num_l = 0;      //蜂鸣周期1
						beep_buf.beep_short = 1;	  //一短
						beep_buf.beep_long  = 3;	  //
					}
					else
					{
						if(moto_control_data.moto_control[MOTO_N_1] != MOTO_HIDE_LOCATION)
						{
							moto_control_data.moto_control[MOTO_N_1] = MOTO_HIDE_LOCATION;
							beep_buf.beep_num_h = 1;      //蜂鸣周期1
							beep_buf.beep_num_l = 0;      //蜂鸣周期1
							beep_buf.beep_short = 1;	  //一短
							beep_buf.beep_long  = 0;	  //
						}
					}
				}
			}
			cmd_delay = 0;
		}
		if(cmd_delay < CMD_DELAY_T)
		{
			cmd_delay++;
		}
		if(auto_run_flg == 0)
		{
//***********定时运行********************************************************
#if(MACHINE_MODE==2)	//单杆
			if(machine_status.device.timing & 0x0000ff00)//烘干倒计时
			{
				if(++timing[0] >= 6000)//1分钟
				{
					timing[0] = 0;
					machine_status.device.timing -= 0x00000100;
				}
			}
			else
			{
				timing[0] = 0;
				device_control.heat_control = 0;
			}
			if(machine_status.device.timing & 0x00ff0000)//风干倒计时
			{
				if(++timing[1] >= 6000)//1分钟
				{
					timing[1] = 0;
					machine_status.device.timing -= 0x00010000;
				}
			}
			else
			{
				timing[1] = 0;
				device_control.fan_control = 0;
			}
			if(machine_status.device.timing & 0xff000000)//消毒倒计时
			{
				if(++timing[2] >= 6000)//1分钟
				{
					timing[2] = 0;
					machine_status.device.timing -= 0x01000000;
				}
			}
			else
			{
				timing[2] = 0;
				device_control.stzn_control = 0;
			}
#else
			if(machine_status.device.timing & 0x00ff0000)//烘干倒计时
			{
				if(++timing[0] >= 6000)//1分钟
				{
					timing[0] = 0;
					machine_status.device.timing -= 0x00010000;
				}
			}
			else
			{
				timing[0] = 0;
				device_control.heat_control = 0;
			}
			if(machine_status.device.timing & 0x0000ff00)//风干倒计时
			{
				if(++timing[1] >= 6000)//1分钟
				{
					timing[1] = 0;
					machine_status.device.timing -= 0x00000100;
				}
			}
			else
			{
				timing[1] = 0;
				device_control.fan_control = 0;
			}
			if(machine_status.device.timing & 0x000000ff)//消毒倒计时
			{
				if(++timing[2] >= 6000)//1分钟
				{
					timing[2] = 0;
					machine_status.device.timing -= 0x00000001;
				}
			}
			else
			{
				timing[2] = 0;
				device_control.stzn_control = 0;
			}
#endif
		}
		if(moto_control_data.moto_reset_flg[MOTO_N_1] == 1)
		{
			moto_control_data.moto_reset_flg[MOTO_N_1] = 0;
			beep_buf.beep_num_h = 0;      //蜂鸣周期1
			beep_buf.beep_num_l = 1;      //蜂鸣周期1
			beep_buf.beep_short = 2;	  //3短
			beep_buf.beep_long  = 0;	  //
		}
		if(moto_control_data.moto_limit_flg[MOTO_N_1])
		{
			moto_control_data.moto_limit_flg[MOTO_N_1] = 0;
			beep_buf.beep_num_h = 0;      //蜂鸣周期1
			beep_buf.beep_num_l = 1;      //蜂鸣周期1
			beep_buf.beep_short = 2;	  //3短
			beep_buf.beep_long  = 0;	  //
		}
//***********状态更新********************************************************
		{
			machine_status.device.now_location_1 = (moto_control_data.location[0] - MIN_LOCATION_C_DRV)/((MAX_LOCATION_C_DRV-MIN_LOCATION_C_DRV)/100);
			if(device_control.fan_control == 1)
			{
				machine_status.device.dull = 1;
			}
			else if(device_control.heat_control == 1)
			{
				machine_status.device.dull = 2;
			}
			else
			{
				machine_status.device.dull = 0;
			}
			machine_status.device.stzn = device_control.stzn_control;
			if(device_control.led_level != 0)
			{
				machine_status.device.lighting = 1;
			}
			else
			{
				machine_status.device.lighting = 0;
			}
			if(machine_status.device.lighting == 0)
			{
				machine_status.device.lumin = 1;
			}
			else
			{
				machine_status.device.lumin = device_control.led_level/10;
			}
			
			machine_status.device.now_location_1 = (moto_control_data.location[0] - MIN_LOCATION_C_DRV)/((MAX_LOCATION_C_DRV-MIN_LOCATION_C_DRV)/100);
		}
		if(vUART2TxProcess.Cnt == 0)//数据全部发送完毕
		{
			if(send_delay++ > 30)//300ms间隔
			{
				send_delay = 30;
				if(machine_status.mode_start == 1)
				{
					MiSendNotify();
				}
			}
		}
		else
		{
			send_delay = 0;
		}
		if(moto_control_data.err_num[MOTO_N_1] == 1)//过流保护
		{
			if(vUART1TxProcess.Cnt == 0)//数据全部发送完毕
			{
				moto_control_data.err_num[MOTO_N_1] = 0;
				SpeakSendReport(REPORT_OVERLOAD1);
			}
		}
		BeepDrv(&beep_buf);
		return events ^ SOS_EVENT_KEY_PROCESS;
	}
	return 0;
}

volatile uint8_t speak_send_buf[10];
void SpeakSendReport(uint8_t cmd)
{
	uint8_t check_sum = 0;
	uint8_t index = 0;
	static uint8_t dt = 0;
	speak_send_buf[0] = 0xA5;
	speak_send_buf[1] = 0XFA;
	speak_send_buf[2] = 0X00;
	speak_send_buf[3] = 0X03;
	speak_send_buf[4] = cmd;
	speak_send_buf[5] = 0X00;
	check_sum = speak_send_buf[0]+speak_send_buf[1]+speak_send_buf[2]+speak_send_buf[3]+speak_send_buf[4]+speak_send_buf[5];
	speak_send_buf[6] = check_sum;
	UartSendGroup((uint8_t *)speak_send_buf,7);
}

uint8_t mi_send_buf[200];
void MiSendModePid(void)
{
	uint16_t send_len = 0;
	uint8_t check_sum = 0;
	uint8_t index = 0;
	mi_send_buf[0] = MI_HEADER2;
	mi_send_buf[1] = MI_HEADER1;
	mi_send_buf[2] = MI_CMD_SET;
	memcpy(&mi_send_buf[5],MI_MODEL,strlen(MI_MODEL));
	mi_send_buf[5+strlen(MI_MODEL)] = 0x20;
	memcpy(&mi_send_buf[5+strlen(MI_MODEL)+1],MI_PID,strlen(MI_PID));
	send_len = strlen(MI_MODEL)+strlen(MI_PID)+1;
	mi_send_buf[3] = (uint8_t)(send_len>>8);
	mi_send_buf[4] = (uint8_t)(send_len);
	check_sum = 0;
	for(index = 0;index < (send_len+5);index++)
	{
		check_sum += mi_send_buf[index];
	}
	mi_send_buf[send_len+5] 	= check_sum;
	mi_send_buf[send_len+5+1] 	= MI_END;
	Uart2SendGroup(mi_send_buf,(send_len+5+1+1));
}

void MiSendWifiPairing(void)//启动配网
{
	uint8_t check_sum = 0;
	uint8_t index = 0;
	mi_send_buf[0] = MI_HEADER2;
	mi_send_buf[1] = MI_HEADER1;
	mi_send_buf[2] = MI_CMD_CONNECT;
	mi_send_buf[3] = 0X00;
	mi_send_buf[4] = 0X01;
	mi_send_buf[5] = 0x02;
	check_sum = 0;
	for(index = 0;index < 6;index++)
	{
		check_sum += mi_send_buf[index];
	}
	mi_send_buf[6] = check_sum;
	mi_send_buf[7] = MI_END;
	Uart2SendGroup(mi_send_buf,8);
}


void MiSendNotify(void)//通知
{
	static uint32_t first_send = 0x00003fff;
	uint8_t i;
	uint8_t check_sum = 0;
	uint8_t index = 0;
	mi_send_buf[0] = MI_HEADER2;
	mi_send_buf[1] = MI_HEADER1;
	mi_send_buf[2] = MI_CMD_TX_ATT;
	i = 0;
	if((machine_status.device.config != machine_status.last_device.config) || (first_send & 0x00000001))
	{
		first_send &= ~0x00000001;
		machine_status.last_device.config = machine_status.device.config;
		mi_send_buf[5+i] = 4;//SIID
#if(MACHINE_MODE==2)	//双杆//DP15 上报配置
		mi_send_buf[6+i] = 7;//PIID
#else
		mi_send_buf[6+i] = 3;//PIID
#endif
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.config>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.config>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.config>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.config);//数据
		i += 7;
	}else if((machine_status.device.custom_location_1 != machine_status.last_device.custom_location_1) || (first_send & 0x00000002))
	{
#if(MACHINE_MODE==2)	//双杆//DP15 上报配置
		first_send &= ~0x00000002;
		machine_status.last_device.custom_location_1 = machine_status.device.custom_location_1;
		mi_send_buf[5+i] = 4;//SIID
		mi_send_buf[6+i] = 4;//PIID
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.custom_location_1>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.custom_location_1>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.custom_location_1>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.custom_location_1);//数据
		i += 7;
	}else if((machine_status.device.custom_location_2 != machine_status.last_device.custom_location_2) || (first_send & 0x00000004))
	{
		first_send &= ~0x00000004;
		machine_status.last_device.custom_location_2 = machine_status.device.custom_location_2;
		mi_send_buf[5+i] = 4;//SIID
		mi_send_buf[6+i] = 5;//PIID
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.custom_location_2>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.custom_location_2>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.custom_location_2>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.custom_location_2);//数据
		i += 7;
#else
		first_send &= ~0x00000002;
		machine_status.last_device.custom_location_1 = machine_status.device.custom_location_1;
		mi_send_buf[5+i] = 4;//SIID
		mi_send_buf[6+i] = 1;//PIID
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.custom_location_1>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.custom_location_1>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.custom_location_1>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.custom_location_1);//数据
		i += 7;
#endif
	}else if((machine_status.device.dull != machine_status.last_device.dull) || (first_send & 0x00000008))//干燥功能
	{
		first_send &= ~0x00000008;
		machine_status.last_device.dull = machine_status.device.dull;
		mi_send_buf[5+i] = 2;//SIID
		mi_send_buf[6+i] = 4;//PIID
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.dull>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.dull>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.dull>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.dull);//数据
		i += 7;
	}else if((machine_status.device.err != machine_status.last_device.err) || (first_send & 0x00000010))//故障上报
	{
		first_send &= ~0x00000010;
		machine_status.last_device.err = machine_status.device.err;
		mi_send_buf[5+i] = 2;//SIID
		mi_send_buf[6+i] = 1;//PIID
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.err>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.err>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.err>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.err);//数据
		i += 7;
	}else if((machine_status.device.lumin != machine_status.last_device.lumin) || (first_send & 0x00000020))//亮度
	{
		first_send &= ~0x00000020;
		machine_status.last_device.lumin = machine_status.device.lumin;
		mi_send_buf[5+i] = 3;//SIID
		mi_send_buf[6+i] = 2;//PIID
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.lumin>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.lumin>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.lumin>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.lumin);//数据
		i += 7;
	}else if((machine_status.device.now_location_1 != machine_status.last_device.now_location_1) || (first_send & 0x00000040))//当前1号晾杆位置
	{
		first_send &= ~0x00000040;
		machine_status.last_device.now_location_1 = machine_status.device.now_location_1;
		mi_send_buf[5+i] = 2;//SIID
		mi_send_buf[6+i] = 6;//PIID
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.now_location_1>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.now_location_1>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.now_location_1>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.now_location_1);//数据
		i += 7;
#if(MACHINE_MODE==2)	//双杆//DP15 上报配置
	}else if((machine_status.device.now_location_2 != machine_status.last_device.now_location_2) || (first_send & 0x00000080))//当前2号晾杆位置
	{
		first_send &= ~0x00000080;
		machine_status.last_device.now_location_2 = machine_status.device.now_location_2;
		mi_send_buf[5+i] = 4;//SIID
		mi_send_buf[6+i] = 3;//PIID
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.now_location_2>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.now_location_2>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.now_location_2>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.now_location_2);//数据
		i += 7;
#endif
	}else if((machine_status.device.set_location_1 != machine_status.last_device.set_location_1) || (first_send & 0x00000100))//设定1号晾杆位置
	{
		first_send &= ~0x00000100;
		machine_status.last_device.set_location_1 = machine_status.device.set_location_1;
#if(MACHINE_MODE==2)	//双杆//DP15 上报配置
		mi_send_buf[5+i] = 4;//SIID
		mi_send_buf[6+i] = 1;//PIID
#else
		mi_send_buf[5+i] = 2;//SIID
		mi_send_buf[6+i] = 3;//PIID
#endif
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.set_location_1>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.set_location_1>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.set_location_1>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.set_location_1);//数据
		i += 7;
#if(MACHINE_MODE==2)	//双杆//DP15 上报配置
	}else if((machine_status.device.set_location_2 != machine_status.last_device.set_location_2) || (first_send & 0x00000200))//设定2号晾杆位置
	{
		first_send &= ~0x00000200;
		machine_status.last_device.set_location_2 = machine_status.device.set_location_2;
		mi_send_buf[5+i] = 4;//SIID
		mi_send_buf[6+i] = 2;//PIID
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.set_location_2>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.set_location_2>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.set_location_2>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.set_location_2);//数据
		i += 7;
#endif
	}else if((machine_status.device.timing != machine_status.last_device.timing) || (first_send & 0x00000800))//设定定时
	{
		first_send &= ~0x00000800;
		machine_status.last_device.timing = machine_status.device.timing;
#if(MACHINE_MODE==2)	//双杆//DP15 上报配置
		mi_send_buf[5+i] = 4;//SIID
		mi_send_buf[6+i] = 6;//PIID
#else
		mi_send_buf[5+i] = 4;//SIID
		mi_send_buf[6+i] = 2;//PIID
#endif
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.timing>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.timing>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.timing>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.timing);//数据
		i += 7;
#if(MACHINE_MODE==2)	//双杆
	}else if((machine_status.device.set_location_all != machine_status.last_device.set_location_all) || (first_send & 0x00000400))//设定所有晾杆位置
	{
		first_send &= ~0x00000400;
		machine_status.last_device.set_location_all = machine_status.device.set_location_all;
		mi_send_buf[5+i] = 2;//SIID
		mi_send_buf[6+i] = 3;//PIID
		mi_send_buf[7+i] = MI_ATT_INT32;//数据类型
		mi_send_buf[8+i] = (uint8_t)(machine_status.device.set_location_all>>24);//数据
		mi_send_buf[9+i] = (uint8_t)(machine_status.device.set_location_all>>16);//数据
		mi_send_buf[10+i] = (uint8_t)(machine_status.device.set_location_all>>8);//数据
		mi_send_buf[11+i] = (uint8_t)(machine_status.device.set_location_all);//数据
		i += 7;
#endif
	}else if((machine_status.device.stzn != machine_status.last_device.stzn) || (first_send & 0x00001000))//设定1号晾杆位置
	{
		first_send &= ~0x00001000;
		machine_status.last_device.stzn = machine_status.device.stzn;
#if(MACHINE_MODE==2)	//双杆
		mi_send_buf[5+i] = 4;//SIID
		mi_send_buf[6+i] = 8;//PIID
#else
		mi_send_buf[5+i] = 2;//SIID
		mi_send_buf[6+i] = 5;//PIID
#endif
		mi_send_buf[7+i] = MI_ATT_BOOL;//数据类型
		mi_send_buf[8+i] = machine_status.device.stzn;//数据
		i += 4;
	}else if((machine_status.device.lighting != machine_status.last_device.lighting) || (first_send & 0x00002000))//照明开关
	{
		first_send &= ~0x00002000;
		machine_status.last_device.lighting = machine_status.device.lighting;
		mi_send_buf[5+i] = 3;//SIID
		mi_send_buf[6+i] = 1;//PIID
		mi_send_buf[7+i] = MI_ATT_BOOL;//数据类型
		mi_send_buf[8+i] = machine_status.device.lighting;//数据
		i += 4;
	}
	
	mi_send_buf[3] = (uint8_t)(i>>8);
	mi_send_buf[4] = (uint8_t)(i);

	check_sum = 0;
	for(index = 0;index < (i + 5);index++)
	{
		check_sum += mi_send_buf[index];
	}
	mi_send_buf[i+5] = check_sum;
	mi_send_buf[i+6] = MI_END;
	if(i > 0)
	{
		Uart2SendGroup(mi_send_buf,(i + 7));
	}
}
