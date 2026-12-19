#ifndef __APP_H_
#define __APP_H_

#include "main.h"
#include "usart.h"
#include "tim.h"
#include "math.h"
#include "string.h"
#include "stdio.h"
#include "PID.h" 
#include "IIC.h"
#include "IO.h"
#include "IOExp.h"
#include "stdbool.h"
#define STM32_FLASH_SIZE 256 	 		//ËùÑ¡STM32µÄFLASHÈÝÁ¿´óÐ¡(µ¥Î»ÎªK)
#if STM32_FLASH_SIZE < 256
#define STM_SECTOR_SIZE 1024 //×Ö½Ú
#else
#define STM_SECTOR_SIZE 2048
#endif

#define STM32_FLASH_BASE    0x08000000   	//STM32 FLASHµÄÆðÊ¼µØÖ·
#define FLASH_APP1_ADDR			0x08009000  	//Ó¦ÓÃ³ÌÐòÆðÊ¼µØÖ·(´æ·ÅÔÚFLASH)
#define FLASH_APP1_Status		0x08008800  	//×´Ì¬´æ·ÅµØÖ·

// ºËÐÄPWM/TIMÅäÖÃ£¨°´ÄãµÄÒªÇóÉèÖÃ£©
#define Time_Cnt 500                  // TIM8µÄARRÖµ£¨ÖÜÆÚ×Ü¼ÆÊýÖµ£©
#define PWM_MAX_SCALE_DEFAULT 100     // PWMÄ¬ÈÏ×î´ó±ÈÀý£¨100%£©
#define PWM_MAX_SCALE_HARD_LIMIT 100  // PWMÓ²¼þ×î´ó±ÈÀý£¨100%£¬ÔÊÐí100%Õ¼¿Õ±È£©
#define BOARD_COUNT_EEPROM_ADDR 0x200   // æ¿æ•°ä¿å­˜åœ°å€

/*****************************ºê¶¨Òå*******************************************************/
#define HEADER								0
#define PACKAGELENGTH					1
#define COMMANDDATD						2
// -------------------------- ´«¸ÐÆ÷/¿ØÖÆ²ÎÊý --------------------------
#define PT100_MAX_CHANNEL       128      // PT100×î´ó²É¼¯Í¨µÀÊý
#define NTC_B_VALUE             3435    // NTC´«¸ÐÆ÷BÖµ£¨¿ÉÐ£×¼£©
#define NTC_RP_VALUE            10000   // NTC³£ÎÂµç×è£¨10K£©
#define NTC_T2_VALUE            298.15f // 25¡æ¶ÔÓ¦¾ø¶ÔÎÂ¶È£¨273.15+25£© 
#define PID_LOW_TEMP_LIMIT      10.0f   // PIDµÍÎÂ±£»¤ãÐÖµ£¨¡æ£©
// -------------------------- ´®¿ÚÖ¸ÁîÂë --------------------------
#define Info_Query						0xFF		//¶Á°æ±¾
#define Set_All_Out_Y    			0x01		//ÉèÖÃÈ«²¿Êä³öY
#define Set_One_Out_Y    			0x02		//ÉèÖÃµ¥¸öÊä³öY
#define Get_Out_Y    					0x03		//¶ÁÈ¡Êä³öY
#define Get_In_X    					0x04		//¶ÁÈ¡ÊäÈëX
#define Set_NTC_PID_Chanle  	0x05		//ÉèÖÃPID²É¼¯Í¨µÀ
#define Get_All_Temp          0x06		//»ñÈ¡ËùÓÐµ¯Í·ÎÂ¶ÈÖµ
#define Set_Temp     					0x07		//ÉèÖÃÎÂ¶È
#define Set_PID_EN     				0x08		//PID¹¤×÷Ê¹ÄÜ(¿ØÖÆÖ¸¶¨ÇøÓò)
#define Get_PID_Temp					0x09		//»ñÈ¡PIDÍ¨µÀÎÂ¶È
#define Get_PID_Data					0x0A		//»ñÈ¡PID²ÎÊýÉèÖÃ
#define Set_PID_Data					0x0B		//Ð´ÈëPID²ÎÊýÉèÖÃ
#define Get_PID_Chanle_4CH		0x0C		//»ñÈ¡4Í¨µÀPID²É¼¯Í¨µÀ
#define Get_Set_Temp          0x0D    // ¶ÁÈ¡ËÄ¸öÇøÓòÉèÖÃµÄÎÂ¶È
#define Get_PID_EN_4CH        0x0E    // ÐÂÔö£º»ñÈ¡4Í¨µÀPIDÊ¹ÄÜ×´Ì¬
// ÐÂÔö´®¿ÚÖ¸Áî£º¶ÁÈ¡ÇøÓò×´Ì¬Êý×é
#define Get_Area_State      	0x0F    // ¶ÁÈ¡4ÇøÓò×´Ì¬£¨Ö¸ÁîÂë0x0F£©
#define Set_PWM_Max_Scale   	0x10  // ÉèÖÃPWM×î´óÁ¿³ÌÖ¸ÁîÂë
#define Get_PWM_Max_Scale   	0x11  // ¶ÁÈ¡PWM×î´óÁ¿³ÌÖ¸ÁîÂë£¨¿ÉÑ¡£¬½¨ÒéÅäÌ×ÊµÏÖ£©
#define Get_ERR_FLAG    			0x20		//¶ÁÈ¡´íÎó×´Ì¬
#define Get_Single_Temp       0x13    // »ñÈ¡µ¥¸öµ¯Í·ÎÂ¶È
#define Get_MB_Temp       		0x14    // »ñÈ¡Ö÷°åÎÂ¶È
#define SetPF_Temp       			0x15    // ÉèÖÃÅÅ·çÎÂ¶È

#define IAP_Reset							0xFA		//Çå³ýIAP±êÖ¾Î»£¬²¢¸´Î»
#define Cmd_Forwarding				0xEE		//×ª·¢Ö¸Áî

// ÐÂÔö´®¿ÚÖ¸Áî£ºÉèÖÃ²âÎÂ°å¸öÊý
#define Set_BOARD_NUMB        0x12		//ÉèÖÃ²âÎÂ°å¸öÊý
//Ð£×¼Ö¸Áî:
//#define Set_Calib_Offset      0x15    //	Ð£×¼µ¥Í¨µÀ
#define Get_TempBoard_Calib   0x16  	//	²éµ¥°åÆ«ÒÆ
#define Get_All_Calib         0x18  	//²éÈ«²¿Æ«ÒÆ
#define Calib_All_Channels    0x19 		//Ð£×¼È«²¿ÎÂ¶È
#define Clear_All_Calib       0x1A    //Çå³ýÈ«²¿Æ«ÒÆ

// -------------------------- ²âÎÂ°åÖ¸ÁîÂë --------------------------
#define CMD_RECV_TEMP_BOARD  	0x30  //  0x30 ÊÇ²âÎÂ°å·¢Êý¾Ý¹ýÀ´µÄÖ¸Áî
#define CMD_RECV_CALIB_BOARD  0x31

#define EN_EAB()  		HAL_GPIO_WritePin(EAB_GPIO_Port,EAB_Pin,GPIO_PIN_RESET)
#define DIS_EAB()  	HAL_GPIO_WritePin(EAB_GPIO_Port,EAB_Pin,GPIO_PIN_SET)

#define SET_S0()  		HAL_GPIO_WritePin(S0_GPIO_Port,S0_Pin,GPIO_PIN_SET)
#define RESET_S0()  	HAL_GPIO_WritePin(S0_GPIO_Port,S0_Pin,GPIO_PIN_RESET)
#define SET_S1()  		HAL_GPIO_WritePin(S1_GPIO_Port,S1_Pin,GPIO_PIN_SET)
#define RESET_S1()  	HAL_GPIO_WritePin(S1_GPIO_Port,S1_Pin,GPIO_PIN_RESET)



// -------------------------- ÏµÍ³´íÎóÂë --------------------------
typedef enum
{
	SYS_OK							=	0x00,			//ÏµÍ³Õý³£
	SYS_FAN1_ERR					=	0x01,			//1·ç»ú¹ýÔØ´íÎó
	SYS_FAN2_ERR				  =	0x02,			//2·ç»ú¹ýÔØ´íÎó
	SYS_FAN3_ERR			    =	0x03,			//3·ç»ú¹ýÔØ´íÎó	
	SYS_FAN4_ERR		      =	0x04,			//4·ç»ú¹ýÔØ´íÎó
	SYS_PACK_ERR				=	0x05,			//ÐÄÌø°üÒì³£	
	SYS_SMOKE1_ERR			= 0x06,			//ÑÌ¸Ð1Òì³£
	SYS_SMOKE2_ERR			= 0x07,			//ÑÌ¸Ð2Òì³£
	SYS_SMOKE3_ERR			= 0x08,			//ÑÌ¸Ð3Òì³£
	SYS_SMOKE4_ERR			= 0x09,     //ÐÂÔö:ÑÌ¸Ð4Òì³£
	SYS_FAN1_NC_ERR     = 0x0A,   //1ºÅ·ç»úÎ´ÎüºÏ
  SYS_FAN2_NC_ERR     = 0x0B,   //2ºÅ·ç»úÎ´ÎüºÏ
	SYS_VALVE1_POS_ERR  = 0x0C,   //1ºÅ·ç·§²»µ½Î»
  SYS_VALVE2_POS_ERR  = 0x0D,   //2ºÅ·ç·§²»µ½Î»
}TEMP_ERR;
// -------------------------- ´®¿ÚÏìÓ¦Âë --------------------------
typedef enum
{
	RESPONSE_Correct					=	0x01,			//ÃüÁîÕýÈ·
	RESPONSE_Error						=	0x02,   	//ÃüÁî´íÎó
	RESPONSE_VoidCom					=	0x03,    	//ÃüÁîÎÞÐ§
	RESPONSE_Void							=	0x55, 		//¿ÕÓ¦´ð
	RESPONSE_VoidCommand			=	0xFF,			//ÎÞÐ§ÃüÁî
	RESPONSE_VerifyError			=	0xAA,			//Ð£Ñé³ö´í
	RESPONSE_OperationSuccess =	0x11,			//²Ù×÷³É¹¦
	RESPONSE_OperationFail		=	0x22,			//²Ù×÷Ê§°Ü
	RESPONSE_Busy							=	0x33,			//Ó¦´ðÃ¦
}Ack;

// ********** 1. ¶¨Òå°²È«ÃÅÒý½Å±êÊ¶£¨³£Á¿£¬ÓÃÓÚÊý×é³õÊ¼»¯£©**********
typedef enum
{
    SAFE_OUT_Y01 = 0,  // ¶ÔÓ¦PEout(2)
    SAFE_OUT_Y03 = 1,  // ¶ÔÓ¦PEout(0)
    SAFE_OUT_Y05 = 2,  // ¶ÔÓ¦PBout(8)
    SAFE_OUT_Y35 = 3   // ¶ÔÓ¦PBout(14)
} SafeOut_ID_t;
// ************************ 2.¶¨ÒåÍ¨µÀÅäÖÃ½á¹¹Ìå ************************
typedef struct
{
    uint8_t PT100_Chan;    // ¸ÃÍ¨µÀ¶ÔÓ¦µÄPT100²É¼¯Í¨µÀ
    SafeOut_ID_t SafeOut;  // °²È«ÃÅÒý½Å±êÊ¶£¨Ìæ»»Ô­uint8_t£¬ÓÃÃ¶¾Ù³£Á¿£©
    uint32_t PWM_Channel;  // TIM8µÄPWMÍ¨µÀ£¨CH1-CH4£©
    bool FS_OFF;           // ¸ÃÍ¨µÀµÄ°²È«ÃÅ¸´Î»±ê¼Ç
    bool Superheat;        // ¸ÃÍ¨µÀµÄÅÅ·ç×´Ì¬
} Channel_Config_t;


// -------------------------- ÇøÓò×´Ì¬Ã¶¾Ù£¨ÐÂÔö£© --------------------------
typedef enum {
	  AREA_WAIT = 0,         // ¿ÕÏÐ×´Ì¬
	  AREA_RUN = 1,         // ÔËÐÐ×´Ì¬
    AREA_STOP = 2,        // Í£Ö¹×´Ì¬
//    AREA_FORCE_UNLOCK = 3 // Ç¿ÖÆ½âËø×´Ì¬
} Area_State_E;

// -------------------------- °´¼ü/Ö¸Ê¾µÆ/µç´ÅÃÅÓ³Éäºê --------------------------
//***************** £¨ÐÂÔö4Í¨µÀ£©**********************//
// °´¼üÒý½ÅÓ³Éä£º¶Ë¿Ú + Òý½Å  //£¨ÐÂÔö4Í¨µÀ£© 
#define START_BTN_PORT(ch)    ((ch)==0?GPIOE:(ch)==1?GPIOC:(ch)==2?GPIOC:(ch)==3?GPIOB:GPIOA)   //X01-E5 X03-C13 X05-C15 X20-B1
#define START_BTN_PIN(ch)     ((ch)==0?GPIO_PIN_5:(ch)==1?GPIO_PIN_13:(ch)==2?GPIO_PIN_15:(ch)==3?GPIO_PIN_1:GPIO_PIN_0)
#define STOP_BTN_PORT(ch)     ((ch)==0?GPIOE:(ch)==1?GPIOC:(ch)==2?GPIOC:(ch)==3?GPIOE:GPIOA)   //X02-E6 X04-C14 X06-C0 X21-E7
#define STOP_BTN_PIN(ch)      ((ch)==0?GPIO_PIN_6:(ch)==1?GPIO_PIN_14:(ch)==2?GPIO_PIN_0:(ch)==3?GPIO_PIN_7:GPIO_PIN_0)
// Ö¸Ê¾µÆ/µç´ÅÃÅÒý½Å
#define START_LED_PIN(ch)    8   //Y10  å¯åŠ¨ç¯
#define STOP_LED_PIN(ch)     ((ch)==0?16:(ch)==1?17:(ch)==2?18:(ch)==3?19:0)  //Y20 Y21 Y22 Y23  Í£Ö¹µÆ
#define LOCK_PIN(ch)         ((ch)==0?1:(ch)==1?3:(ch)==2?5:(ch)==3?29:0)     //Y01 Y03 Y05 Y35  ÃÅËø



// -------------------------- °´¼ü²ÎÊýºê£¨ÐÂÔö£© --------------------------
#define LONG_PRESS_TIME 2000  // ³¤°´2Ãë£¨ms£©
#define KEY_DEBOUNCE_TIME 20  // °´¼üÏû¶¶Ê±¼ä£¨ms£©


// -------------------------- È«¾Ö±äÁ¿ÉùÃ÷ --------------------------
extern uint8_t SYS_Status;// ÏµÍ³×´Ì¬
extern Channel_Config_t ChannelConfig[4];// 4Í¨µÀÅäÖÃ
extern uint8_t RX_Receive_State;// ´®¿Ú½ÓÊÕÍê³É±ê¼Ç
extern uint8_t TEMP_Receive_State;// ´®¿Ú½ÓÊÕÍê³É±ê¼Ç

extern bool Run_Status;// ÔËÐÐ×´Ì¬/PIDÈ«¾ÖÊ¹ÄÜ
extern bool PID_EN[4];                   // 4¸öÍ¨µÀ¶ÀÁ¢PIDÊ¹ÄÜ
extern uint16_t NTCValue[128];// NTCÔ­Ê¼ADCÖµ£¨12Í¨µÀ£©
extern uint16_t TempValue[128];
extern uint16_t TempValue_Avg[128];// ×ª»»ºóÎÂ¶ÈÖµ£¨0.01¡æµ¥Î»£©
extern int16_t TempBoard_Calib[16][8];

extern uint16_t Temp_Array[8];
extern uint8_t PF_Temp;
extern uint8_t PID_Early[4];

// -------------------------- ÐÂÔöÈ«¾Ö±äÁ¿ÉùÃ÷ --------------------------
extern Area_State_E Area_State_Array[4];    // 4ÇøÓòÔËÐÐ/Í£Ö¹/½âËø×´Ì¬
extern bool Force_Unlock_State[4];          // 4ÇøÓòÇ¿ÖÆ½âËø×´Ì¬£¨true=½âËø£©
extern uint32_t Stop_Key_Press_Time[4];     // Í£Ö¹°´Å¥°´ÏÂ¼ÆÊ±
extern bool Stop_Key_State[4];              // Í£Ö¹°´Å¥µ±Ç°×´Ì¬£¨Ïû¶¶ºó£©

extern void    FLASH_PageErase(uint32_t PageAddress);

void Set_SafeOut(SafeOut_ID_t safe_id, bool state);
void Update_Area_Led(uint8_t ch);
void LED_Run(void);
void Test_Init(void);
void System_Command(void);
void Temp_Command(void);
void CountALLTMP(void);
uint16_t ContTMP(uint16_t adc);
void System_UART_Receiver(void);
void Return_OperateState(UART_HandleTypeDef *huart,uint8_t RetComd);
void Return_DataFrame(UART_HandleTypeDef *huart,uint8_t* SourceBuffer,uint8_t DataLength);
void TIM2_Global_Interrupt(void);
void TIM8_UpDate_Interrupt(void);
uint8_t IAP_Write_Appbin(uint32_t WriteAddr,uint8_t *pBuffer,uint32_t NumToWrite);
void Update_Area_Led(uint8_t ch);  // Ö¸Ê¾µÆ¸üÐÂº¯Êý£¨ÐÂÔöÉùÃ÷£©

//ÐÂÔö
void RS485_Send(uint8_t* Data,uint8_t Len);
void PC485_Send(uint8_t* Data,uint8_t Len);
void RS485_Send_Calib_Request(uint8_t target_addr, uint8_t ch, uint16_t target_temp);
void RS485_Send_Calib_Query(uint8_t target_addr);
void RS485_Send_Clear_Calib(uint8_t target_addr);
void RS485_Send_Save_Calib(uint8_t target_addr);
void Parse_TempBoard_Calib(uint8_t *rx_buf);
void Parse_Temp_Packet(uint8_t *rx_buf, uint8_t board_addr);
void Poll_Temp_Boards(void);
void TempBoard_UART_Receiver(void);
void RS485_Send_Read_Request(uint8_t target_addr);

void PT100_Channel_Init(void);
void PT100_Select_Channel(uint8_t channel);
void Get_All_Temp_To_Array(void);
#endif
