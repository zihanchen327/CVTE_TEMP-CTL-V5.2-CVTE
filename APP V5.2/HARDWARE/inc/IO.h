#ifndef __IO_H_
#define __IO_H_

#include "main.h"
#include "APP.h"


void Set_One_IO_OUT(uint8_t Chanle,uint8_t EN);
void Set_All_IO_OUT(uint8_t* EN);
void Get_Out_IO(uint8_t* Data);
void Get_In_IO(uint8_t* Data);
void Signal_Dispose(void);
void Radiating(void);

// -------------------------- 新增函数声明 --------------------------
void Area_Button_Process(void);  // 区域按钮处理

// 声明手动锁操作函数（对外接口）
void Clear_Manual_Op_Lock(uint8_t ch);
void Set_Manual_Op_Lock(uint8_t ch);
bool Get_Manual_Op_Lock(uint8_t ch);
#endif
