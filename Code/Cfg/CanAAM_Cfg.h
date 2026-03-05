/***********************************************************************************************************************
**--------------------------------------------------------------------------------------------------------------------**
** Copyright (c) 2021 by G-Pulse.		All rights reserved.
** This software is copyright protected and proprietary to G-Pulse.
** G-Pulse grants to you only those rights as set out in the license conditions.
** All other rights remain with G-Pulse.
**--------------------------------------------------------------------------------------------------------------------**
**
* Administrative Information
* $Namespace_: ..\ CanAAM$
* $Class_____: C$
* $Name______: CanAAM_Cfg.h$
* $ArVeri____: 1$
* FcVeri____: 1.0.1
* $Author____: nixianyin$
*
* $Configuration or generate Date,Time: 9:17 . 2025/12/11 $
**
**--------------------------------------------------------------------------------------------------------------------**
** MAY BE CHANGED BY USER [Yes/No]: Yes
**--------------------------------------------------------------------------------------------------------------------**
** DESCRIPTION:
** CanAAM driver CFG header file
***********************************************************************************************************************/
#ifndef CANAAM_CFG_H_
#define CANAAM_CFG_H_

/***********************************************************************************************************************
**                        				Other Header File Inclusion                    								  **
***********************************************************************************************************************/
#include "Std_Types.h"
#include "Cdd_CanAAM_Up_Cbk.h"
#include "Can_17_McmCan.h"
/***********************************************************************************************************************
**                        				Macro Definition                        								      **
***********************************************************************************************************************/
#define CANAAM_EVBUS_CHANNEL                 					(0U)
#define CANAAM_TBUS_CHANNEL                  					(1U)

#define CANAAM_MAX_CHANNEL_NUMBER                 				(2U)

/*CanId Fitter Number */
#define CANAAM_CANID_FITTER_MAX_NUMBER         					(7U)

/*Secmode Aes Key Id */
#define CANAAM_REF_SECMODE_AES_KEYID            				(CRY_HSM_SYMMETRIC_PLAINKEY_KEYID6)
#define CANAAM_REF_SECMODE_SESS_ALIVE_AES_KEYID     			(CRY_HSM_SHEKEY_RAM_KEY)
/*Secmode mac Key Id */

#define HSM_USED                                    			STD_ON
#define SchM_Enter_CanAAM_Operation()  							//SuspendAllInterrupts()
#define SchM_Exit_CanAAM_Operation()   							// ResumeAllInterrupts()

/***********************************************************************************************************************
**                        				Fixed Definition                        								      **
***********************************************************************************************************************/
/*CMAMC Counter Threshould Value for Auth. Current BJ is Fixed */
#define CANAAM_CMAMC_CNT_THRESHOULD_VALUE           			(0xFF00FFU)
#define CANAAM_CMAMC_CNT_INTERVAL_THRESHOULD_VALUE           	(0x3U)
#define CANAAM_CYCLE_TIME                       				(5U)   /*ms*/

/***********************************************************************************************************************
**                        				Global Variables With Declaration											  **
***********************************************************************************************************************/

#endif /* CANAAM_CFG_H_ */

/***********************************************************************************************************************
* $ArchiVer History:$
V1
This module manages the initialization sequence of Fee Data->QsM block->NvM block.and the calling interface of
	Fls Fee QsM NvM mainfunction.
***********************************************************************************************************************/

/***********************************************************************************************************************
* $FcVer History:$
* $FcVer History:$
1.0.0:
2021.12.20: initialization version
1.0.1:
2022.01.27: add CanAAM_NormalRunnable function and add arbitration between QsM and NvM scheduled function
1.0.2:
2022.04.19: Add comment for variable,type define and function
1.0.3;
19.06.2023 SN   1:Modify code style
				2:Modify the api of CanAAM_SetModeState,and add CanAAM_ModePreToNorTriggerCbk and
				CanAAM_ModeNorToPreTriggerCbk api in this function
				3:fix code ,when only using QsM module.
1.0.4;
17.01.2024 SN   1:Add arbitration function for Fls and Gp_Fls, Fee and Gp_QsFee
29.01.2024 SN   1:Delete invalid handle
1.0.5:
11.03.2025 SN   modify GpFlash Interface in CanAAM_NormalRunable
1.0.6:
06.05.2025 SN   use new way of module arbitration.
***********************************************************************************************************************/
