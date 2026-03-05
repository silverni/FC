#include "CanAAM_Types.h"


/***********************************************************************************************************************
**--------------------------------------------------------------------------------------------------------------------**
** Copyright (c) 2021 by G-Pulse.		All rights reserved.
** This software is copyright protected and proprietary to G-Pulse.
** G-Pulse grants to you only those rights as set out in the license conditions.
** All other rights remain with G-Pulse.
**--------------------------------------------------------------------------------------------------------------------**
**
* Administrative Information
* Namespace_: ..\ CanAAM
* Class_____: C
* Name______: CanAAM_Cfg.h
* ArVeri____: 1
* FcVeri____: 1.0.1
* Author____: nixianyin
*
* Configuration or generate Date,Time: 9:17 . 2021/11/11 
**
**--------------------------------------------------------------------------------------------------------------------**
** MAY BE CHANGED BY USER [Yes/No]: Yes
**--------------------------------------------------------------------------------------------------------------------**
** DESCRIPTION:
** CanAAM driver CFG header file
***********************************************************************************************************************/

/***********************************************************************************************************************
**                        				Other Header File Inclusion                    								  **
***********************************************************************************************************************/
#include "CanAAM_CfgData.h"
#include "CanAAM_Cbk.h"

#include "CanIf.h"
/*other FC header file inclusion if necessary*/

/***********************************************************************************************************************
**                        				Macro Definition                        								      **
***********************************************************************************************************************/

/***********************************************************************************************************************
**                        				Global Variables With Declaration											  **
***********************************************************************************************************************/


#define CANAAM_CONST_FAR_DATA_ALIGN4_START
#include "CanAAM_MemMap.h"

 const CanAAM_ChannelCfgType CanAAM_ChannelCfg_lcatst[CANAAM_MAX_CHANNEL_NUMBER] =
 {
		{
			.ChannelId_u8 = Can_17_McmCanConf_CanController_EVBUS,
			.CanIdFitter_au32 =
			{
				0x8EU,0x301U,0x351U,0x303U,
				0x7E0U,0x737U,0x7DFU,
			},
			.RxPduCfg_ast =
			{
				{ .PduType_en = CANAAM_PDU_TYPE_AUTH_SESS_ALIVE_E, .PduId_u16 = CanAAMConf_CddComIfUpperLayerRxPdu_CanAAM_AuthTesterSessAlive_EVBUS,.PduLength_u8 = 8U},
				{ .PduType_en = CANAAM_PDU_TYPE_AUTH_REQ_CON_E, .PduId_u16 = CanAAMConf_CddComIfUpperLayerRxPdu_CanAAM_AuthTesterReqCon_EVBUS,.PduLength_u8 = 8U},
			},
			.TxPduCfg_ast =
			{
				{ .PduCalloutFunc_pf = ComCallBack_GWAuthState_DBUS,
				  .PduType_en = CANAAM_PDU_TYPE_AUTH_STATE_E,
				  .PduId_u16 = CanIfConf_CanIfTxPduCfg_EVBUS_CanAAM_AuthDgResState_EVBUS,
				  .CycTimeMs_u16 = 20,
				  .TriggerTime_u8 = 3U,
				  .PduLength_u8 = 8U
				},
				{ .PduCalloutFunc_pf = CANAAM_NULL_PTR,
				  .PduType_en = CANAAM_PDU_TYPE_AUTH_RES_CON_E,
				  .PduId_u16 = CanIfConf_CanIfTxPduCfg_EVBUS_CanAAM_AuthDgResCon_EVBUS,
				  .CycTimeMs_u16 = 10,
				  .TriggerTime_u8 = 1U,
				  .PduLength_u8 = 8U
				}
			},
		},
		{
			.ChannelId_u8 = Can_17_McmCanConf_CanController_TBUS,
			.CanIdFitter_au32 =
			{
				0x8FU,0x302U,0x352U,0x303U,
				0x7E0U,0x737U,0x7DFU,
			},
			.RxPduCfg_ast =
			{
				{ .PduType_en = CANAAM_PDU_TYPE_AUTH_SESS_ALIVE_E, .PduId_u16 = CanAAMConf_CddComIfUpperLayerRxPdu_CanAAM_AuthTesterSessAlive_TBUS,.PduLength_u8 = 8U},
				{ .PduType_en = CANAAM_PDU_TYPE_AUTH_REQ_CON_E, .PduId_u16 = CanAAMConf_CddComIfUpperLayerRxPdu_CanAAM_AuthTesterReqCon_TBUS,.PduLength_u8 = 8U},
			},
			.TxPduCfg_ast =
			{
				{ .PduCalloutFunc_pf = ComCallBack_GWAuthState_DBUS,
				  .PduType_en = CANAAM_PDU_TYPE_AUTH_STATE_E,
				  .PduId_u16 = CanIfConf_CanIfTxPduCfg_TBUS_CanAAM_AuthDgResState_TBUS,
				  .CycTimeMs_u16 = 20,
				  .TriggerTime_u8 = 3U,
				  .PduLength_u8 = 8U
				},
				{ .PduCalloutFunc_pf = CANAAM_NULL_PTR,
				  .PduType_en = CANAAM_PDU_TYPE_AUTH_RES_CON_E,
				  .PduId_u16 = CanIfConf_CanIfTxPduCfg_TBUS_CanAAM_AuthDgResCon_TBUS,
				  .CycTimeMs_u16 = 10,
				  .TriggerTime_u8 = 1U,
				  .PduLength_u8 = 8U
				}
			},
		},
 };






#define CANAAM_CONST_FAR_DATA_ALIGN4_STOP
#include "CanAAM_MemMap.h"


/***********************************************************************************************************************
* ArchiVer History:
V1
This module manages the initialization sequence of Fee Data->QsM block->NvM block.and the calling interface of
	Fls Fee QsM NvM mainfunction.
***********************************************************************************************************************/

/***********************************************************************************************************************
* FcVer History:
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
