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
* Name______: CanAAM.c
* ArVeri____: 1
* FcVeri____: 1.0.3
* Author____: nixianyin
**
**--------------------------------------------------------------------------------------------------------------------**
** MAY BE CHANGED BY USER [Yes/No]: No
**--------------------------------------------------------------------------------------------------------------------**
** DESCRIPTION:
** CanAAM driver source file
***********************************************************************************************************************/

/***********************************************************************************************************************
**                        				Other Header File Inclusion                    								  **
***********************************************************************************************************************/
#include "CanAAM_CfgData.h"
#include "CanAAM_Cbk.h"
#include "CanIf.h"
#include "Gp_SecMod.h"
#include "Cry_HsmTypes.h"
#include "Gp_Lib.h"
#include "Gp_DiagLib.h"

extern void CanAAM_TestMainFunction(void);

/***********************************************************************************************************************
**                        					  Macro Definition                        								  **
***********************************************************************************************************************/
#define CANAAM_CANID_PRV_MSB_BIT_RESET                  0x3FFFFFFFu
/***********************************************************************************************************************
**                        					 Typedef Definition                        								  **
***********************************************************************************************************************/
typedef struct
{
	uint32 AuthCnt_u32;
	uint8  SessKeyRamData_au8[16U];
	uint8 RandomData1_au8[6U];
	uint8 RandomData2_au8[8U];
	uint8 SrcRamData1_au8[6U];
	uint8 SrcRamUserData_au8[4U];
	uint8 SrcRamData2_au8[6U];
	uint8 EncryptRamData_au8[16U];
	uint8 AuthData1_au8[6U];
	uint8 AuthData2_au8[6U];
}CanAAM_AuthRamDataType;


typedef struct
{
	uint8 RandomData2_au8[6U];
	uint8 EncryptAuthData1_au8[16U];
	uint8 EncryptAuthData2_au8[16U];
	uint8 EncryptSessData_au8[16U];
	uint8 EncryptMacData_au8[16U];
	uint8 RamKeyData_au8[16];
}CanAAM_DemoAuthRamDataType;


typedef struct
{
	uint32 AuthCnt_u32;
	uint32 SrcDataLen_u32;
	uint32 EncryptDataLen_u32;
	uint8  SrcRamData_au8[16U];
	uint8  EncryptRamData_au8[16U];
}CanAAM_SessMsgRamDataType;



typedef struct
{
	uint32  KeyId_u32;
	uint32  jobkeyId_u32;
	uint8*  SrcData_pu8;
	uint32  SrcDataLen_u32;
	uint8*  EncryData_pu8;
	uint32* EncryDataLen_pu32;
}CanAAM_AuthAesEcbType;

typedef struct
{
	boolean RxFlg_b;
	uint8   Cmd_u8;
	uint8   SubCmd_u8;
	uint8   AuthData1_au8[6U];
}CanAAM_RxAuthData1MsgDataType;

typedef struct
{
	boolean RxFlg_b;
	uint8   Cmd_u8;
	uint8   RandomData_u8[7U];
}CanAAM_RxSessAliveMsgDataType;

typedef struct
{
    CanAAM_RxAuthData1MsgDataType AuthMsgData_st;
    CanAAM_RxSessAliveMsgDataType SessAliveMsgData_st;
    CanAAM_AuthRamDataType        AuthRamData_st;
    CanAAM_SessMsgRamDataType     SessMsgRamData_st;
	uint8                         CanAAM_AuthResBuf_au8[CANAAM_MSG_BUFF_SIZE];
    CanAAM_HandleInfoType         HandleInfo_st;
}CanAAM_ChRamDataType;
/*LV-B*/
#define CANAAM_CLEAR_FAR_DATA_ALIGN4_START
#include "CanAAM_MemMap.h"
CanAAM_ChRamDataType CanAAM_ChRamData_ast[CANAAM_MAX_CHANNEL_NUMBER];
#define CANAAM_CLEAR_FAR_DATA_ALIGN4_STOP
#include "CanAAM_MemMap.h"
/*LV-E*/

/* aggregated RAM context accessors */
#define CANAAM_AUTH_MSG(Ch)        (CanAAM_ChRamData_ast[(Ch)].AuthMsgData_st)
#define CANAAM_SESS_MSG(Ch)        (CanAAM_ChRamData_ast[(Ch)].SessAliveMsgData_st)
#define CANAAM_AUTH_RAM(Ch)        (CanAAM_ChRamData_ast[(Ch)].AuthRamData_st)
#define CANAAM_SESS_RAM(Ch)        (CanAAM_ChRamData_ast[(Ch)].SessMsgRamData_st)
#define CANAAM_AUTH_RES_BUF(Ch)    (CanAAM_ChRamData_ast[(Ch)].CanAAM_AuthResBuf_au8)
#define CANAAM_HANDLE_INFO(Ch)     (CanAAM_ChRamData_ast[(Ch)].HandleInfo_st)

/*LV-B*/
#define CANAAM_INIT_FAR_DATA_ALIGN4_START
#include "CanAAM_MemMap.h"
/*aes128 key*/
Cry_HsmAES128PlainKeyType 	Aes128_SessAlivePlainKey_ltst_ast[CANAAM_MAX_CHANNEL_NUMBER] = {
	{
		.Flag = CRY_HSM_PLAINKEY_FLAG_SYMMETRIC_KEY,
		.PlainKeyLen = 16u,
		.PlainKeyData = {0U}
	},
	{
		.Flag = CRY_HSM_PLAINKEY_FLAG_SYMMETRIC_KEY,
		.PlainKeyLen = 16u,
		.PlainKeyData = {0U}
	},
		
};

CanAAM_DemoAuthRamDataType CanAAM_DemoAuthRamData_ltst =
{
		.RandomData2_au8={0x7,0x8,0x9,0xA,0xB,0xC},
		.EncryptAuthData1_au8 = {0x48,0xBA,0xF0,0x07,0x31,0xAD,0x26,0x0E,0x8A,0x3D,0x1B,0x58,0x68,0x7E,0x2A,0x45},
		.EncryptAuthData2_au8 = {0x5C,0x51,0xD6,0xE9,0x16,0xB6,0xA3,0x6D,0x7B,0x28,0x08,0x37,0x57,0x99,0xCE,0x0B},
		.EncryptSessData_au8  = {0xF9,0xFD,0x8F,0x28,0xAD,0x60,0xCF,0x8E,0x02,0x4E,0x36,0x2F,0x2F,0x8F,0xF0,0x45},
		.EncryptMacData_au8   = {0xE8,0x93,0x40,0xEE,0x1B,0x8D,0xEE,0x24,0x37,0xD6,0x80,0x75,0xF4,0x93,0x57,0x2C},
};
#define CANAAM_INIT_FAR_DATA_ALIGN4_STOP
#include "CanAAM_MemMap.h"
/*LV-E*/

/***********************************************************************************************************************
**                  					   Global Variables Definition            						  		      **
***********************************************************************************************************************/
/*LV-B*/
#define CANAAM_INIT_FAR_DATA_ALIGN4_START
#include "CanAAM_MemMap.h"
/* CanAAM mode variable ,*/

#define CANAAM_INIT_FAR_DATA_ALIGN4_STOP
#include "CanAAM_MemMap.h"
/*LV-E*/
/***********************************************************************************************************************
**                						Static Local Function Declaration    					        		      **
***********************************************************************************************************************/
#define CANAAM_CODE_START
#include "CanAAM_MemMap.h"

CANAAM_STATIC_ void CanAAM_InTriggerMsg(CanAAM_ChannelIdType channelIdx_u8, uint8 txIdx_u8);
CANAAM_STATIC_ void CanAAM_InTriggerResultMsg(CanAAM_ChannelIdType channelIdx_u8, uint8 txIdx_u8, uint8* Buf_pu8);
CANAAM_STATIC_ void CanAAM_InMonitorTime(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InPollingReceviedPdu(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InPollingTransmitPdu(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InAuthSequenceHandle(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InAuthErrorCodeHandle(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InAuthStateIdle(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InAuthStateGetRandomDataFromHsm(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InAuthStateCaliFirstAuthResult(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InAuthStateWaitAndCompare1stAuthResult(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InAuthStateCaliCounter(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InAuthStateCali2ndAuthDataAndResult(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InAuthStateWaitFinalAuthResult(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InAuthStateKeepActiveSession(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InRouteHandleFunc(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InAuthCheckSessionMsg(CanAAM_ChannelIdType channelIdx_u8, uint8* Data_pu8, uint8* ErrorCode_pu8);
CANAAM_STATIC_ void CanAAM_InResetAuthPro(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ void CanAAM_InSetTimeOutValue(CanAAM_ChannelIdType channelIdx_u8, uint16 TimeOutValue_u16);
CANAAM_STATIC_ void CanAAM_InPadingBuf(uint8* Data_pu8, uint8 value_u8, uint8 len_u8);
CANAAM_STATIC_ void CanAAM_InMsgInitRxRam(void);
CANAAM_STATIC_ void CanAAM_InMsgInitTxRam(void);
CANAAM_STATIC_ boolean CanAAM_InAuthCheckCmcCntValid(uint32 InputCnt_u32, uint32 LocCnt_u32);
CANAAM_STATIC_ Std_ReturnType CanAAM_InCheckTriggerAuthStateMsgCondition(CanAAM_ChannelIdType channelIdx_u8);
CANAAM_STATIC_ uint8 CanAAM_InXorData(uint8 InitData_u8, uint8* Data_Pu8, uint8 Datalength_u8);
CANAAM_STATIC_ uint8 CanAAM_InGetTxPduIdxByType(CanAAM_ChannelIdType channelIdx_u8, CanAAM_PduType_te pduType_en);
CANAAM_STATIC_ uint8 CanAAM_InGetRxPduIdxByType(CanAAM_ChannelIdType channelIdx_u8, CanAAM_PduType_te pduType_en);
CANAAM_STATIC_ Std_ReturnType CanAAM_InAesEcbEncrypt(uint32 jobkeyId_u32, uint8* data_pu8, uint8* out_pu8);
CANAAM_STATIC_ boolean CanAAM_InGetChannelAndRxIndex(PduIdType pduId, CanAAM_ChannelIdType* channelIdx_pu8, uint8* rxIdx_pu8);
CANAAM_STATIC_ boolean CanAAM_InGetChannelIdxByBusId(uint8 busId, CanAAM_ChannelIdType* channelIdx_pu8);

#define CANAAM_CODE_STOP
#include "CanAAM_MemMap.h"

#define CANAAM_CONST_FAR_DATA_ALIGN4_START
#include "CanAAM_MemMap.h"
/* CAAAM MainState */
const CanAAM_AuthProcFuncType CanAAM_InAuthProcFunc[CanAAM_AuthProcMaxNumber_e] =
{
		&CanAAM_InAuthStateIdle,
		&CanAAM_InAuthStateGetRandomDataFromHsm,
		&CanAAM_InAuthStateCaliFirstAuthResult,
		&CanAAM_InAuthStateWaitAndCompare1stAuthResult,
		&CanAAM_InAuthStateCaliCounter,
		&CanAAM_InAuthStateCali2ndAuthDataAndResult,
		&CanAAM_InAuthStateWaitFinalAuthResult,
		&CanAAM_InAuthStateKeepActiveSession,
};
#define CANAAM_CONST_FAR_DATA_ALIGN4_STOP
#include "CanAAM_MemMap.h"

#define CANAAM_CODE_START
#include "CanAAM_MemMap.h"

CANAAM_STATIC_ boolean CanAAM_InGetChannelAndRxIndex(PduIdType pduId, CanAAM_ChannelIdType* channelIdx_pu8, uint8* rxIdx_pu8)
{
	uint8 chLoop_u8;
	uint8 pduLoop_u8;
	const CanAAM_ChannelCfgType* chCfg_lpst;
	boolean retVal_b = FALSE;
	for(chLoop_u8 = 0U; chLoop_u8 < CANAAM_MAX_CHANNEL_NUMBER; chLoop_u8++)
	{
		chCfg_lpst = &CanAAM_ChannelCfg_lcatst[chLoop_u8];
		for(pduLoop_u8 = 0U; pduLoop_u8 < CANAAM_RX_PDU_PER_CHANNEL; pduLoop_u8++)
		{
			if(chCfg_lpst->RxPduCfg_ast[pduLoop_u8].PduId_u16 == pduId)
			{
				*channelIdx_pu8 = chLoop_u8;
				*rxIdx_pu8      = pduLoop_u8;
				retVal_b = TRUE;
				break;
			}
		}
		if(retVal_b == TRUE)
		{
			break;
		}
	}
	return retVal_b;
}

CANAAM_STATIC_ boolean CanAAM_InGetChannelIdxByBusId(uint8 busId, CanAAM_ChannelIdType* channelIdx_pu8)
{
	uint8 chLoop_u8;
	boolean retVal_b = FALSE;
	for(chLoop_u8 = 0U; chLoop_u8 < CANAAM_MAX_CHANNEL_NUMBER; chLoop_u8++)
	{
		if(CanAAM_ChannelCfg_lcatst[chLoop_u8].ChannelId_u8 == busId)
		{
			*channelIdx_pu8 = chLoop_u8;
			retVal_b = TRUE;
			break;
		}
	}
	return retVal_b;
}

CANAAM_STATIC_ uint8 CanAAM_InGetTxPduIdxByType(CanAAM_ChannelIdType channelIdx_u8, CanAAM_PduType_te pduType_en)
{
	uint8 pduIdx_u8;
	uint8 retIdx_u8 = 0xFFU;

	for (pduIdx_u8 = 0U; pduIdx_u8 < CANAAM_TX_PDU_PER_CHANNEL; pduIdx_u8++)
	{
		if (CanAAM_ChannelCfg_lcatst[channelIdx_u8].TxPduCfg_ast[pduIdx_u8].PduType_en == pduType_en)
		{
			retIdx_u8 = pduIdx_u8;
			break;
		}
	}
	return retIdx_u8;
}

CANAAM_STATIC_ uint8 CanAAM_InGetRxPduIdxByType(CanAAM_ChannelIdType channelIdx_u8, CanAAM_PduType_te pduType_en)
{
	uint8 pduIdx_u8;
	uint8 retIdx_u8 = 0xFFU;

	for (pduIdx_u8 = 0U; pduIdx_u8 < CANAAM_RX_PDU_PER_CHANNEL; pduIdx_u8++)
	{
		if (CanAAM_ChannelCfg_lcatst[channelIdx_u8].RxPduCfg_ast[pduIdx_u8].PduType_en == pduType_en)
		{
			retIdx_u8 = pduIdx_u8;
			break;
		}
	}
	return retIdx_u8;
}

#define CANAAM_CODE_STOP
#include "CanAAM_MemMap.h"


/***********************************************************************************************************************
**                        					  Macro Definition                        								  **
***********************************************************************************************************************/
#define CANAAM_CLEAR_TRANSMIT_PDU_CYC(Ch, PduIdx)		(CANAAM_HANDLE_INFO((Ch)).PduHandle_tst.TxPdu_tst[(PduIdx)].CycCnt_u16 = 0U)
#define CANAAM_SET_TRANSMIT_PDU_TIME(Ch, PduIdx, Time)	(CANAAM_HANDLE_INFO((Ch)).PduHandle_tst.TxPdu_tst[(PduIdx)].TriggerTime_u8 = (Time))
#define CANAAM_GET_TRANSMIT_PDU_TIME(Ch, PduIdx)	(CANAAM_HANDLE_INFO((Ch)).PduHandle_tst.TxPdu_tst[(PduIdx)].TriggerTime_u8)
#define CANAAM_CLEAR_TRANSMIT_PDU_TIME(Ch, PduIdx)	    (CANAAM_SET_TRANSMIT_PDU_TIME((Ch), (PduIdx),0U))
#define CANAAM_CHECK_TRANSMIT_PDU_FLAG_INVALID(Ch, PduIdx)		(CANAAM_HANDLE_INFO((Ch)).PduHandle_tst.TxPdu_tst[(PduIdx)].TriggerTime_u8 == 0U)

#define CANAAM_GET_AUTH_STATE(Ch)	                    (CANAAM_HANDLE_INFO((Ch)).AuthProInfo_tst.AuthState_u8)

#define CANAAM_GET_AUTH_MSG(Ch)                      (CANAAM_AUTH_MSG((Ch)))
#define CANAAM_GET_SESS_MSG(Ch)                      (CANAAM_SESS_MSG((Ch)))
#define CANAAM_AUTH_MSG_DATA(Ch)                       CANAAM_GET_AUTH_MSG(Ch)
#define CANAAM_SESS_ALIVE_MSG_DATA(Ch)                  CANAAM_GET_SESS_MSG(Ch)

#define CANAAM_IN_CHECK_TIME_OUT(Ch)                     (CANAAM_HANDLE_INFO((Ch)).MonitorTime_u16 == 0U)

#define CANAAM_IN_SET_NEXT_AUTH_PROC(Ch, AuthProc_te)   (CANAAM_HANDLE_INFO((Ch)).AuthProInfo_tst.AuthProState_te =  (AuthProc_te))
#define CANAAM_IN_GET_AUTH_PROC(Ch)                    (CANAAM_HANDLE_INFO((Ch)).AuthProInfo_tst.AuthProState_te)

#define CANAAM_IN_SET_ERR_CODE(Ch, ErrCode) 				(CANAAM_HANDLE_INFO((Ch)).AuthProInfo_tst.AuthErrCode_u8     =  (ErrCode))
/***********************************************************************************************************************
**                 							  Function Source Code          					  		              **
***********************************************************************************************************************/
#define CANAAM_CODE_START
#include "CanAAM_MemMap.h"
/***********************************************************************************************************************
** Function Name    : CanAAM_InCheckOtherChannelInAuthProcessing
** Service ID       : None
** Sync/Async       : Synchronous
** Reentrancy       : Non_Reentrancy
** Parameter[in]    : channelIdx_u8 当前通道号
** Parameter[inout] : None
** Parameter[out]   : None
** Return Value     : Std_ReturnType (E_OK)
** Description      : 检查所有非当前通道的执行状态，若为非Idle和非KeepActiveSession，则清除接收标志并设置错误码0x10
***********************************************************************************************************************/
CANAAM_STATIC_ boolean CanAAM_InCheckOtherChannelInAuthProcessing(CanAAM_ChannelIdType channelIdx_u8)
{
	boolean Ret_b = FALSE;
	CanAAM_AuthProStateType Authstate_te;
	uint8 chIdx_u8;
	for(chIdx_u8 = 0U; chIdx_u8 < CANAAM_MAX_CHANNEL_NUMBER; chIdx_u8++)
	{
		if(chIdx_u8 == channelIdx_u8) 
		{

		}
		else
		{
           	Authstate_te = CANAAM_HANDLE_INFO(chIdx_u8).AuthProInfo_tst.AuthProState_te;
		   	if((Authstate_te != CanAAM_AuthStateIdle_e) && (Authstate_te != CanAAM_AuthStateKeepActiveSession_e))
			{
				Ret_b = TRUE;
				break;
			}
			else
			{

			}
		}
		 
		
	}
	return Ret_b;
}
/***********************************************************************************************************************
** Function Name	: CanAAM_InSetTimeOutValue
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ Std_ReturnType CanAAM_InAesEcbEncrypt (uint32 jobkeyId_u32,
								 uint8  *SrcData_pu8,
								 uint8  *EncryData_pu8)
{
	uint32 EncryDataLen_u32 = CANAAM_AES_ECB_DATA_LENGTH;
	Std_ReturnType  Ret_u8 = E_NOT_OK;
	Ret_u8 = Gp_SecMod_AesEncrypt(jobkeyId_u32,NULL_PTR,0U,
			SrcData_pu8,CANAAM_AES_ECB_DATA_LENGTH,
			EncryData_pu8,&EncryDataLen_u32,
			HSM_AES_MODE_ECB,GP_SECMOD_SINGLECALL_e);
	return Ret_u8;
}



/***********************************************************************************************************************
** Function Name	: CanAAM_InSetTimeOutValue
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InPadingBuf(uint8* Data_pu8,uint8 value_u8,uint8 len_u8)
{
	uint8 loop_u8 = 0U;
	for(loop_u8 = 0U; loop_u8 < len_u8; loop_u8++)
	{
		*Data_pu8 = value_u8;
		Data_pu8++;
	}
}
/***********************************************************************************************************************
** Function Name	: CanAAM_InSetTimeOutValue
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InSetTimeOutValue(CanAAM_ChannelIdType channelIdx_u8, uint16 TimeOutValue_u16)
{
	CANAAM_HANDLE_INFO(channelIdx_u8).MonitorTime_u16 = (TimeOutValue_u16/CANAAM_CYCLE_TIME);
}

/***********************************************************************************************************************
** Function Name	: v
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InMonitorTime(CanAAM_ChannelIdType channelIdx_u8)
{
	if(CANAAM_HANDLE_INFO(channelIdx_u8).MonitorTime_u16 != 0U)
	{
		CANAAM_HANDLE_INFO(channelIdx_u8).MonitorTime_u16--;
	}
}

/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthCheckCmcCnt
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Check CMAC Counter in valid rang
***********************************************************************************************************************/
CANAAM_STATIC_ boolean CanAAM_InAuthCheckCmcCntValid(uint32 InputCnt_u32, uint32 LocCnt_u32)
{

	boolean rte_b 			= FALSE;
	uint32  IntervalCnt_u32 = 0U;
	if(InputCnt_u32 >= LocCnt_u32)
	{
		IntervalCnt_u32 = InputCnt_u32 - LocCnt_u32;
	}
	else
	{
		IntervalCnt_u32 = InputCnt_u32 + (CANAAM_CMAMC_CNT_THRESHOULD_VALUE - LocCnt_u32) + 1U;
	}

	if(IntervalCnt_u32 >  CANAAM_CMAMC_CNT_INTERVAL_THRESHOULD_VALUE)
	{
		rte_b = FALSE;
	}
	else
	{
		rte_b = TRUE;
	}

	return rte_b;

}
/***********************************************************************************************************************
** Function Name	: CanAAM_InTriggerMsg
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: Mailbox:    NetworkId
** 					  PduInfoPtr: Pdu Info
** Parameter[inout]	: None
** Parameter[out]	: E_OK: 	condition is ok
** 					  E_NOT_OK: condition is not ok
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InTriggerMsg(CanAAM_ChannelIdType channelIdx_u8, uint8 txIdx_u8)
{
	uint8 TriggerTime_u8 = 0U;
	if(CANAAM_GET_TRANSMIT_PDU_TIME(channelIdx_u8, txIdx_u8) == 0U)
	{
	TriggerTime_u8 = CanAAM_ChannelCfg_lcatst[channelIdx_u8].TxPduCfg_ast[txIdx_u8].TriggerTime_u8;
	CANAAM_SET_TRANSMIT_PDU_TIME(channelIdx_u8, txIdx_u8, TriggerTime_u8);
	CANAAM_CLEAR_TRANSMIT_PDU_CYC(channelIdx_u8, txIdx_u8);
	}
	else
	{
		/* MISRA: intentionally empty */
	}
}
/***********************************************************************************************************************
** Function Name	: v
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InTriggerResultMsg(CanAAM_ChannelIdType channelIdx_u8, uint8 txIdx_u8,uint8* Buf_pu8)
{
	CanAAM_TxPduHandleType* TxPduHan_lpst;
	TxPduHan_lpst = &CANAAM_HANDLE_INFO(channelIdx_u8).PduHandle_tst.TxPdu_tst[txIdx_u8];
	Gp_Lib_MemCopy8(TxPduHan_lpst->DataRam_au8,Buf_pu8,CANAAM_MSG_BUFF_SIZE);
	/*Transmit Pdu*/
	CanAAM_InTriggerMsg(channelIdx_u8, txIdx_u8);

}
/***********************************************************************************************************************
** Function Name	: CanAAM_InResetAuthPro
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Init
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InResetAuthPro(CanAAM_ChannelIdType channelIdx_u8)
{
	CANAAM_HANDLE_INFO(channelIdx_u8).AuthProInfo_tst.AuthErrCode_u8  = CANAAM_AUTH_ERRCODE_NO_ERR;
	CANAAM_HANDLE_INFO(channelIdx_u8).AuthProInfo_tst.AuthProState_te = CanAAM_AuthStateIdle_e;
	CANAAM_HANDLE_INFO(channelIdx_u8).AuthProInfo_tst.AuthState_u8    = CANAAM_AUTH_STATE_AUTHORIZED_FAIL;
	/*Notify GwM */
	CanAAM_GwM_ActiveRoute(channelIdx_u8, FALSE);
}
/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthStateIdle
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InAuthStateIdle(CanAAM_ChannelIdType channelIdx_u8)
{
	uint8*  DataBuf_Pu8;
	/* Check if request connection message is received */
	if((CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b)&&
		(CANAAM_AUTH_MSG_DATA(channelIdx_u8).Cmd_u8 == CANAAM_REQ_MSG_REQ_CON_CMD_VALUE))
	{
		/* Received request connection command, save random data 1 */
		DataBuf_Pu8  = CANAAM_AUTH_MSG_DATA(channelIdx_u8).AuthData1_au8;
		Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).RandomData1_au8,DataBuf_Pu8,6U);
		/* Set timeout value */
		CanAAM_InSetTimeOutValue(channelIdx_u8, CANAAM_AUTH_T0_TIMEOUT);
		/* Update authentication state to authoring */
		CANAAM_HANDLE_INFO(channelIdx_u8).AuthProInfo_tst.AuthState_u8 = CANAAM_AUTH_STATE_AUTHORING;
		/* Transit to next state: Get random number from HSM */
		CANAAM_IN_SET_NEXT_AUTH_PROC(channelIdx_u8, CanAAM_AuthStateGetRandomDataFromHsm_e);
	}
	else
	{
		/* MISRA: intentionally empty */
	}
	CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b = FALSE;
}

/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthStateIdle
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InAuthStateGetRandomDataFromHsm(CanAAM_ChannelIdType channelIdx_u8)
{
	uint8   txIdx_u8;
	uint8*  PduBuf_Pt8;
	PduBuf_Pt8      = CANAAM_AUTH_RES_BUF(channelIdx_u8);
	txIdx_u8 		= CanAAM_InGetTxPduIdxByType(channelIdx_u8, CANAAM_PDU_TYPE_AUTH_RES_CON_E);
	/* Call encryption module to get random number */
#if HSM_USED == STD_OFF
	/* Demo mode: Use predefined random number */
	Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).RandomData2_au8,CanAAM_DemoAuthRamData_ltst.RandomData2_au8,6U);
#else
	/* Get true random number from security module (Note: length must be 4-byte aligned) */
	if(E_OK == Gp_SecMod_Rng(0U,CANAAM_AUTH_RAM(channelIdx_u8).RandomData2_au8,8U))
#endif
	{
		/* Prepare transmit data: Unconnected response command + random data 2 */
		PduBuf_Pt8[0U] = CANAAM_RES_MSG_UNCON_CMD_VALUE;
		PduBuf_Pt8[1U] = 0U;
		Gp_Lib_MemCopy8(&PduBuf_Pt8[CANAAM_AUTH_RESMSG_DATA_POS],CANAAM_AUTH_RAM(channelIdx_u8).RandomData2_au8,6U);
		/* Trigger response message transmission */
		CanAAM_InTriggerResultMsg(channelIdx_u8, txIdx_u8,PduBuf_Pt8);
		/* Set timeout for waiting authentication data */
		CanAAM_InSetTimeOutValue(channelIdx_u8, CANAAM_AUTH_T2_TIMEOUT);
		/* Transit to next state: Calculate first authentication result */
		CANAAM_IN_SET_NEXT_AUTH_PROC(channelIdx_u8, CanAAM_AuthStateCaliFirstAuthResult_e);
	}

	/* Check if timeout occurred */
	if(CANAAM_IN_CHECK_TIME_OUT(channelIdx_u8))
	{
		/* Timeout occurred while waiting for random data, set timeout error */
		CANAAM_IN_SET_ERR_CODE(channelIdx_u8, CANAAM_AUTH_ERRCODE_GET_RANDOM_DATA_REQ_TIMEOUT);
	}
	else
	{
		/* MISRA: intentionally empty */
	}
}
/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthStateCaliFirstAuthResult
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ uint8 CanAAM_InXorData(uint8 InitData_u8,uint8* Data_Pu8,uint8 Datalength_u8)
{
	uint8 Loop_u8 = 0U;
	uint8 RetData_u8 = InitData_u8;
	for(Loop_u8 =0U;Loop_u8<Datalength_u8;Loop_u8++)
	{
		RetData_u8 = RetData_u8^Data_Pu8[Loop_u8];
	}

	return RetData_u8;
}
/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthStateCaliFirstAuthResult
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InAuthStateCaliFirstAuthResult(CanAAM_ChannelIdType channelIdx_u8)
{
	Std_ReturnType  Ret_u8 = E_NOT_OK;
	uint8 IntervalValue_u8 = 0U;
	uint8 Loop_u8;

	/* Prepare AES encryption source data: RandomData1 + UserData(0x01010101) + RandomData2 */
	Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).SrcRamData1_au8,CANAAM_AUTH_RAM(channelIdx_u8).RandomData1_au8,6U);
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[0U] 	= 0x01;
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[1U] 	= 0x01;
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[2U] 	= 0x01;
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[3U]   = 0x01;
	Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).SrcRamData2_au8,CANAAM_AUTH_RAM(channelIdx_u8).RandomData2_au8,6U);

#if HSM_USED == STD_OFF
	/* Demo mode: Use predefined encryption result */
	Ret_u8 = E_OK;
	Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8,CanAAM_DemoAuthRamData_ltst.EncryptAuthData1_au8,16U);

#else
	/* Call AES ECB mode encryption to generate first authentication data */
	Ret_u8 = CanAAM_InAesEcbEncrypt(CANAAM_REF_SECMODE_AES_KEYID,
							CANAAM_AUTH_RAM(channelIdx_u8).SrcRamData1_au8,
							CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8);
#endif
	if(Ret_u8 == E_OK)
	{
		/* Process encrypted data: Step1 - XOR bytes 0-9 of encryption result */
		IntervalValue_u8 = CanAAM_InXorData(CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8[0U],&CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8[1U],9U);
		/* Step2: XOR the result with bytes 10-15 again to generate final auth data 1 */
		for(Loop_u8 = 0U; Loop_u8 < 6U; Loop_u8++)
		{
			CANAAM_AUTH_RAM(channelIdx_u8).AuthData1_au8[Loop_u8] = IntervalValue_u8 ^ CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8[Loop_u8 + 10U];
		}

		/* Transit to next state: Wait and compare first authentication result */
		CANAAM_IN_SET_NEXT_AUTH_PROC(channelIdx_u8, CanAAM_AuthStateWaitAndCompare1stAuthResult_e);
	}
	else
	{
		/* Encryption failed, first authentication data calculation cannot proceed */
		/* MISRA: intentionally empty - Fail Do nothing */
	}

	/* Check if timeout occurred while waiting for authentication data */
	if(CANAAM_IN_CHECK_TIME_OUT(channelIdx_u8))
	{
		/* Timeout occurred, set authentication data request timeout error */
		CANAAM_IN_SET_ERR_CODE(channelIdx_u8, CANAAM_AUTH_ERRCODE_AUTH_DATA_REQ_TIMEOUT);
	}
	else
	{
		/* MISRA: intentionally empty */
	}
}
/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthStateCaliFirstAuthResult
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InAuthStateWaitAndCompare1stAuthResult(CanAAM_ChannelIdType channelIdx_u8)
{
	uint8*  DataBuf_Pu8;
	/* Check if first authentication data message is received */
	if((CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b)&&
		(CANAAM_AUTH_MSG_DATA(channelIdx_u8).Cmd_u8 == CANAAM_REQ_MSG_AUTHDATA1_CMD_VALUE))
	{
		/* Extract authentication data from received message */
		DataBuf_Pu8  = CANAAM_AUTH_MSG_DATA(channelIdx_u8).AuthData1_au8;
		/* Compare received data with calculated AuthData1 */

		if(TRUE == Gp_DiagLib_MemCompareU8U8(DataBuf_Pu8,CANAAM_AUTH_RAM(channelIdx_u8).AuthData1_au8,6U))
		{
			/* Authentication data matched, proceed to counter calculation */
			CanAAM_InSetTimeOutValue(channelIdx_u8, CANAAM_AUTH_T2_TIMEOUT);
			CANAAM_IN_SET_NEXT_AUTH_PROC(channelIdx_u8, CanAAM_AuthStateCaliCounter_e);
		}
		else
		{
			/* Authentication data mismatch, set error code */
			CANAAM_IN_SET_ERR_CODE(channelIdx_u8, CANAAM_AUTH_ERRCODE_AUTH_DATA_INVALID);
		}
	}
	else
	{
		/* MISRA: intentionally empty */
	}
	/*Clear service request */
	CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b = FALSE;

	/* Check if timeout occurred while waiting for authentication data */
	if(CANAAM_IN_CHECK_TIME_OUT(channelIdx_u8))
	{
		/* Timeout occurred, set authentication data request timeout error */
		CANAAM_IN_SET_ERR_CODE(channelIdx_u8, CANAAM_AUTH_ERRCODE_AUTH_DATA_REQ_TIMEOUT);
	}
	else
	{
		/* MISRA: intentionally empty */
	}
}
/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthStateCaliFirstAuthResult
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InAuthStateCaliCounter(CanAAM_ChannelIdType channelIdx_u8)
{
	Std_ReturnType  Ret_u8 = E_NOT_OK;
	uint8 IntervalValue_u8 = 0U;

	Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).SrcRamData1_au8,CANAAM_AUTH_RAM(channelIdx_u8).RandomData2_au8,6U);
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[0U] 	= 0x01;
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[1U] 	= 0x02;
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[2U] 	= 0x03;
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[3U]   = 0x04;
	Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).SrcRamData2_au8,CANAAM_AUTH_RAM(channelIdx_u8).RandomData1_au8,6U);

#if HSM_USED == STD_OFF
	Ret_u8 = E_OK;
	Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8,CanAAM_DemoAuthRamData_ltst.EncryptSessData_au8,16U);
#else
	Ret_u8 = CanAAM_InAesEcbEncrypt(CANAAM_REF_SECMODE_AES_KEYID,
							CANAAM_AUTH_RAM(channelIdx_u8).SrcRamData1_au8,
							CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8);
#endif
	if(Ret_u8 == E_OK)
	{
		/* Process encrypted data: XOR all 16 bytes */
		IntervalValue_u8 = CanAAM_InXorData(CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8[0U],&CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8[1U],15U);
		/* Generate authentication counter: Format V | ~V<<8 | V<<16 */
		CANAAM_AUTH_RAM(channelIdx_u8).AuthCnt_u32 = IntervalValue_u8
										+ ((~IntervalValue_u8<<8U)&0xFF00U)
										+((IntervalValue_u8<<16U)&0xFF0000U);

		/* Save session key for subsequent keep-alive message verification */
		Gp_Lib_MemCopy8(Aes128_SessAlivePlainKey_ltst_ast[channelIdx_u8].PlainKeyData,CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8,16U);
		/* Transit to next state: Calculate second authentication data */
		CANAAM_IN_SET_NEXT_AUTH_PROC(channelIdx_u8, CanAAM_AuthStateCali2ndAuthDataAndResult_e);
	}
	else
	{
		/* Encryption failed, wait for timeout or retry */
		/* MISRA: intentionally empty - Fail Do nothing */
	}
	/* Check if timeout occurred while waiting for authentication data */
	if(CANAAM_IN_CHECK_TIME_OUT(channelIdx_u8))
	{
		/* Timeout occurred, set authentication data request timeout error */
		CANAAM_IN_SET_ERR_CODE(channelIdx_u8, CANAAM_AUTH_ERRCODE_AUTH_DATA_REQ_TIMEOUT);
	}
	else
	{
		/* MISRA: intentionally empty */
	}
}

/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthStateCaliFirstAuthResult
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InAuthStateCali2ndAuthDataAndResult(CanAAM_ChannelIdType channelIdx_u8)
{
	Std_ReturnType  Ret_u8 = E_NOT_OK;
	uint8 IntervalValue_u8 = 0U;
	uint8 Loop_u8;
	uint8*  PduBuf_Pt8;
	uint8 txIdx_u8;

	txIdx_u8 	  = CanAAM_InGetTxPduIdxByType(channelIdx_u8, CANAAM_PDU_TYPE_AUTH_RES_CON_E);
	PduBuf_Pt8    = CANAAM_AUTH_RES_BUF(channelIdx_u8);


	Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).SrcRamData1_au8,CANAAM_AUTH_RAM(channelIdx_u8).RandomData2_au8,6U);
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[0U] 	= 0x02;
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[1U] 	= 0x02;
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[2U] 	= 0x02;
	CANAAM_AUTH_RAM(channelIdx_u8).SrcRamUserData_au8[3U]   = 0x02;
	Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).SrcRamData2_au8,CANAAM_AUTH_RAM(channelIdx_u8).RandomData1_au8,6U);

#if HSM_USED == STD_OFF
	Ret_u8 = E_OK;
	Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8,CanAAM_DemoAuthRamData_ltst.EncryptAuthData2_au8,16U);
#else
	Ret_u8 = CanAAM_InAesEcbEncrypt(CANAAM_REF_SECMODE_AES_KEYID,
							CANAAM_AUTH_RAM(channelIdx_u8).SrcRamData1_au8,
							CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8);
#endif
	if(Ret_u8 == E_OK)
	{
		/* Process encrypted data: XOR bytes 6-15 of encryption result */
		IntervalValue_u8 = CanAAM_InXorData(CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8[6U],&CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8[7U],9U);
		/* XOR result with bytes 0-5 to generate final auth data 2 */
		for(Loop_u8 = 0U; Loop_u8 < 6U; Loop_u8++)
		{
			CANAAM_AUTH_RAM(channelIdx_u8).AuthData2_au8[Loop_u8] = IntervalValue_u8 ^ CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8[Loop_u8];
		}

		/* Prepare authentication success response message */
		PduBuf_Pt8[0U] = CANAAM_RES_MSG_ATHU_SUC_CMD_VALUE;
		PduBuf_Pt8[1U] = 0U;
		Gp_Lib_MemCopy8(&PduBuf_Pt8[CANAAM_AUTH_RESMSG_DATA_POS],CANAAM_AUTH_RAM(channelIdx_u8).AuthData2_au8,6U);
		/* Trigger response message */
		CanAAM_InTriggerResultMsg(channelIdx_u8, txIdx_u8,PduBuf_Pt8);
		/* Set timeout for final authentication result */
		CanAAM_InSetTimeOutValue(channelIdx_u8, CANAAM_AUTH_T2_TIMEOUT);
		/* Transit to next state: Wait for final authentication result */
		CANAAM_IN_SET_NEXT_AUTH_PROC(channelIdx_u8, CanAAM_AuthStateWaitFinalAuthResult_e);
	}
	else
	{
		/* Encryption failed, second authentication data calculation cannot proceed */
		/* MISRA: intentionally empty - Fail Do nothing */
	}
}

/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthStateCaliFirstAuthResult
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InAuthStateWaitFinalAuthResult(CanAAM_ChannelIdType channelIdx_u8)
{
	/* Check if authentication success confirmation message is received */
	if((CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b)&&
		(CANAAM_AUTH_MSG_DATA(channelIdx_u8).Cmd_u8 == CANAAM_REQ_MSG_ATHU_SUC_CMD_VALUE))
	{
		/* Authentication completed successfully, set keep-alive timeout */
		CanAAM_InSetTimeOutValue(channelIdx_u8, CANAAM_AUTH_KEEPALIVE_TIMEOUT);
		/* Transit to keep-alive session state */
		CANAAM_IN_SET_NEXT_AUTH_PROC(channelIdx_u8, CanAAM_AuthStateKeepActiveSession_e);
	    /* Set authentication state to authorized */
	    CANAAM_HANDLE_INFO(channelIdx_u8).AuthProInfo_tst.AuthState_u8= CANAAM_AUTH_STATE_AUTHORIZED_SUCCESSED;
		/*Notify GwM */
		CanAAM_GwM_ActiveRoute(channelIdx_u8, TRUE);
	}
	else
	{
		/* MISRA: intentionally empty */
	}
	/*Clear service request */
	CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b = FALSE;
	/* Check if timeout occurred while waiting for final confirmation */
	if(CANAAM_IN_CHECK_TIME_OUT(channelIdx_u8))
	{
		//CanAAM_InSetErrCode(CANAAM_AUTH_ERRCODE_AUTH_DATA_REQ_TIMEOUT);
		/* Timeout occurred, reset authentication process */
		CanAAM_InResetAuthPro(channelIdx_u8);
	}
	else
	{
		/* MISRA: intentionally empty */
	}
}
/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthStateCaliFirstAuthResult
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InAuthCheckSessionMsg(CanAAM_ChannelIdType channelIdx_u8, uint8* Data_pu8, uint8* ErrorCode_pu8)
{
	uint32 AliveCnt_u32 = 0U;
	*ErrorCode_pu8 = CANAAM_AUTH_ERRCODE_NO_ERR;

	/* Extract and reconstruct counter from received data */
	AliveCnt_u32 = Data_pu8[4U]
			+((Data_pu8[3U]<<8U)&0xFF00U)
			+((Data_pu8[2U]<<16U)&0xFF0000U);
	/* Validate counter value */
	if(FALSE == CanAAM_InAuthCheckCmcCntValid(AliveCnt_u32,CANAAM_AUTH_RAM(channelIdx_u8).AuthCnt_u32))
	{
		/* Counter validation failed */
		*ErrorCode_pu8 = CANAAM_AUTH_ERRCODE_CNT_CHECK_FAIL;
	}
	else
	{

		/* Load session key for CMAC verification */
		if(E_OK == Gp_SecMod_LoadKey(CANAAM_REF_SECMODE_SESS_ALIVE_AES_KEYID,01u,(uint8*)&Aes128_SessAlivePlainKey_ltst_ast[channelIdx_u8].PlainKeyData,CANAAM_AES_RAMKEY_LENGTH))
		{
			/* Prepare source data for CMAC calculation */
			Gp_Lib_MemCopy8(CANAAM_SESS_RAM(channelIdx_u8).SrcRamData_au8,Data_pu8,5U);
			/* Padding with 0x0B */
			CanAAM_InPadingBuf(&CANAAM_SESS_RAM(channelIdx_u8).SrcRamData_au8[5U],CANAAM_ALIVE_MSG_PADDING_VALUE,11U);
#if HSM_USED == STD_OFF
	Gp_Lib_MemCopy8(CANAAM_AUTH_RAM(channelIdx_u8).EncryptRamData_au8,CanAAM_DemoAuthRamData_ltst.EncryptMacData_au8,16U);
#else
			/* Calculate CMAC using AES ECB encryption */
			(void)CanAAM_InAesEcbEncrypt(CANAAM_REF_SECMODE_SESS_ALIVE_AES_KEYID,
				CANAAM_SESS_RAM(channelIdx_u8).SrcRamData_au8,
				CANAAM_SESS_RAM(channelIdx_u8).EncryptRamData_au8);
#endif
			/* Compare first 2 bytes of calculated CMAC with received MAC */
			if(TRUE == Gp_DiagLib_MemCompareU8U8(&Data_pu8[5U],CANAAM_SESS_RAM(channelIdx_u8).EncryptRamData_au8,2U))
			{
				/* CMAC matched, update counter */
				CANAAM_AUTH_RAM(channelIdx_u8).AuthCnt_u32 = AliveCnt_u32;
			}
			else
			{
				/* CMAC mismatch, session verification failed */
				*ErrorCode_pu8 = CANAAM_AUTH_ERRCODE_MAC_CHECK_FAIL;
			}
		}
		else
		{
			/* Failed to load session key, cannot verify CMAC */
			*ErrorCode_pu8 = CANAAM_AUTH_ERRCODE_MAC_CHECK_FAIL;
		}

	}

}
/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthStateKeepActiveSession
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InRouteHandleFunc(CanAAM_ChannelIdType channelIdx_u8)
{
	uint8   txIdx_u8;
	uint8*  PduBuf_Pt8;
	PduBuf_Pt8      = CANAAM_AUTH_RES_BUF(channelIdx_u8);
	txIdx_u8 		= CanAAM_InGetTxPduIdxByType(channelIdx_u8, CANAAM_PDU_TYPE_AUTH_RES_CON_E);
	/* Check if authentication message is received */
	if(CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b)
	{
		/* Check if gateway control command is received */
		if(CANAAM_AUTH_MSG_DATA(channelIdx_u8).Cmd_u8 == CANAAM_REQ_MSG_GW_CMD_VALUE)
		{
			/* Check sub-command: Stop routing */
			if(CANAAM_AUTH_MSG_DATA(channelIdx_u8).SubCmd_u8 == CANAAM_REQ_MSG_GW_SUB_CMD_STOP_ROUTE_VALUE)
			{
				//CanAAM_PduRM_InActiveRoute();
				/* Prepare stop route response */
				PduBuf_Pt8[0U] = CANAAM_REQ_MSG_GW_CMD_VALUE;
				PduBuf_Pt8[1U] = 0U;
				Gp_Lib_MemCopy8(&PduBuf_Pt8[CANAAM_AUTH_RESMSG_DATA_POS],CANAAM_AUTH_RAM(channelIdx_u8).RandomData2_au8,6U);
					CanAAM_InTriggerResultMsg(channelIdx_u8, txIdx_u8,PduBuf_Pt8);
			}
			/* Check sub-command: Start routing */
			else if(CANAAM_AUTH_MSG_DATA(channelIdx_u8).SubCmd_u8 == CANAAM_REQ_MSG_GW_SUB_CMD_START_ROUTE_VALUE)
			{
				//CanAAM_PduRM_ActiveRoute();
				/* Prepare start route response */
				PduBuf_Pt8[0U] = CANAAM_REQ_MSG_GW_CMD_VALUE;
				PduBuf_Pt8[1U] = 0U;
				Gp_Lib_MemCopy8(&PduBuf_Pt8[CANAAM_AUTH_RESMSG_DATA_POS],CANAAM_AUTH_RAM(channelIdx_u8).RandomData2_au8,6U);
					CanAAM_InTriggerResultMsg(channelIdx_u8, txIdx_u8,PduBuf_Pt8);
			}
			else
			{
				/* No action required for other commands */
			}

		
		}
		/* Handle abort connection request */
		else if(CANAAM_AUTH_MSG_DATA(channelIdx_u8).Cmd_u8 == CANAAM_REQ_MSG_ABORT_CON_CMD_VALUE) 
		{
			/* Prepare disconnect response message */
			PduBuf_Pt8[0U] = CANAAM_RES_MSG_DISCON_CMD_VALUE;
			PduBuf_Pt8[1U] = 0U;
			Gp_Lib_MemCopy8(&PduBuf_Pt8[CANAAM_AUTH_RESMSG_DATA_POS],CANAAM_AUTH_RAM(channelIdx_u8).RandomData2_au8,6U);
			/* Trigger disconnect response */
			CanAAM_InTriggerResultMsg(channelIdx_u8, txIdx_u8,PduBuf_Pt8);
			/* Reset authentication process */
			CanAAM_InResetAuthPro(channelIdx_u8);
		}
		else
		{
			/* MISRA: intentionally empty */
		}

		CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b = FALSE;
	}

}
/***********************************************************************************************************************
** Function Name	: CanAAM_InAuthStateKeepActiveSession
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InAuthStateKeepActiveSession(CanAAM_ChannelIdType channelIdx_u8)
{
	uint8   ErrCode_u8 = 0U;
	/* Check if keep-alive message is received */
	if((CANAAM_SESS_ALIVE_MSG_DATA(channelIdx_u8).RxFlg_b)&&
	(CANAAM_SESS_ALIVE_MSG_DATA(channelIdx_u8).Cmd_u8 == CANAAM_REQ_MSG_KEEP_ALIVE_CMD_VALUE))
	{
		/* Validate keep-alive message (counter and CMAC) */
		CanAAM_InAuthCheckSessionMsg(channelIdx_u8, CANAAM_SESS_ALIVE_MSG_DATA(channelIdx_u8).RandomData_u8,&ErrCode_u8);
		if(ErrCode_u8 == CANAAM_AUTH_ERRCODE_NO_ERR)
		{
			/* Keep-alive message valid, refresh timeout */
			CanAAM_InSetTimeOutValue(channelIdx_u8, CANAAM_AUTH_KEEPALIVE_TIMEOUT);
		}
		else
		{
			/* Keep-alive message validation failed, set error */
			CANAAM_IN_SET_ERR_CODE(channelIdx_u8, ErrCode_u8);
		}
	}
	else
	{
		/* MISRA: intentionally empty */
	}

	CANAAM_SESS_ALIVE_MSG_DATA(channelIdx_u8).RxFlg_b = FALSE;

	/* Check if keep-alive timeout occurred */
	if(CANAAM_IN_CHECK_TIME_OUT(channelIdx_u8))
	{
		/* Timeout occurred, no keep-alive message received in time */
		CANAAM_IN_SET_ERR_CODE(channelIdx_u8, CANAAM_AUTH_ERRCODE_SES_HOLD_REQ_TIMEOUT);
	}
	else
	{
		/* MISRA: intentionally empty */
	}

	/* Check if no error occurred, then handle routing requests */
	if(CANAAM_HANDLE_INFO(channelIdx_u8).AuthProInfo_tst.AuthErrCode_u8 == CANAAM_AUTH_ERRCODE_NO_ERR)
	{
		CanAAM_InRouteHandleFunc(channelIdx_u8);

	}
	else
	{
		/* MISRA: intentionally empty */
	}
}
/***********************************************************************************************************************
** Function Name	: CanAAM_AnyPduRxIndication
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: Mailbox:    NetworkId
** 					  PduInfoPtr: Pdu Info
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
CANAAM_STATIC_ void CanAAM_InPollingReceviedPdu(CanAAM_ChannelIdType channelIdx_u8)
{
	uint8 rxIdx_u8;
	uint8 PduLength_u8;
	CanAAM_RxPduHandleType* RxPduHan_lpst = CANAAM_HANDLE_INFO(channelIdx_u8).PduHandle_tst.RxPdu_tst;
	for(rxIdx_u8 = 0U; rxIdx_u8 < CANAAM_RX_PDU_PER_CHANNEL; rxIdx_u8++)
	{
		PduLength_u8  = CanAAM_ChannelCfg_lcatst[channelIdx_u8].RxPduCfg_ast[rxIdx_u8].PduLength_u8;
		SchM_Enter_CanAAM_Operation();
		if(RxPduHan_lpst[rxIdx_u8].IsrRxFlg_b != FALSE)
		{
			RxPduHan_lpst[rxIdx_u8].IsrRxFlg_b   = FALSE;
			*RxPduHan_lpst[rxIdx_u8].PollRxFlg_pb = TRUE;
			Gp_Lib_MemCopy8(RxPduHan_lpst[rxIdx_u8].DataRam_pu8,RxPduHan_lpst[rxIdx_u8].TDataRam_au8,PduLength_u8);
		}
		SchM_Exit_CanAAM_Operation();
	}
}
/***********************************************************************************************************************
** Function Name	: CanAAM_AnyPduRxIndication
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: Mailbox:    NetworkId
** 					  PduInfoPtr: Pdu Info
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
void CanAAM_InPollingTransmitPdu(CanAAM_ChannelIdType channelIdx_u8)
{
	uint8 txIdx_u8;
	uint16 CycTimeMs_u16;
	PduIdType ActualPduId_u16;
	PduInfoType PduInfo;
	const CanAAM_PduExtTxCfgType* TxPduCfg_lpst;
	const CanAAM_ChannelCfgType* chCfg_lpst;
	CanAAM_TxPduHandleType* TxPduHan_lpst;
	chCfg_lpst = &CanAAM_ChannelCfg_lcatst[channelIdx_u8];
	TxPduHan_lpst = CANAAM_HANDLE_INFO(channelIdx_u8).PduHandle_tst.TxPdu_tst;
	for(txIdx_u8 = 0U; txIdx_u8 < CANAAM_TX_PDU_PER_CHANNEL; txIdx_u8++)
	{
		TxPduCfg_lpst = &CanAAM_ChannelCfg_lcatst[channelIdx_u8].TxPduCfg_ast[txIdx_u8];
		if((TxPduHan_lpst[txIdx_u8].TriggerTime_u8 != 0U) &&
		   (TxPduHan_lpst[txIdx_u8].TriggerTime_u8 <= TxPduCfg_lpst->TriggerTime_u8))
		{
			CycTimeMs_u16 = chCfg_lpst->TxPduCfg_ast[txIdx_u8].CycTimeMs_u16;
			ActualPduId_u16 = chCfg_lpst->TxPduCfg_ast[txIdx_u8].PduId_u16;
			TxPduHan_lpst[txIdx_u8].CycCnt_u16 += CANAAM_CYCLE_TIME;
			if(TxPduHan_lpst[txIdx_u8].CycCnt_u16 >= CycTimeMs_u16)
			{
				PduInfo.SduDataPtr = TxPduHan_lpst[txIdx_u8].DataRam_au8;
				PduInfo.SduLength  = TxPduCfg_lpst->PduLength_u8;
				if(NULL_PTR != TxPduCfg_lpst->PduCalloutFunc_pf)
				{
					TxPduCfg_lpst->PduCalloutFunc_pf(ActualPduId_u16,&PduInfo);
				}
				/*Transmit Pdu*/
				(void)CanIf_Transmit(ActualPduId_u16, &PduInfo);
				TxPduHan_lpst[txIdx_u8].CycCnt_u16		= 0U;
				TxPduHan_lpst[txIdx_u8].TriggerTime_u8	--;
			}
		}
	}
}

/***********************************************************************************************************************
** Function Name	: CanAAM_InCheckTriggerAuthStateMsgCondition
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: Mailbox:    NetworkId
** 					  PduInfoPtr: Pdu Info
** Parameter[inout]	: None
** Parameter[out]	: E_OK: 	condition is ok
** 					  E_NOT_OK: condition is not ok
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
Std_ReturnType CanAAM_InCheckTriggerAuthStateMsgCondition(CanAAM_ChannelIdType channelIdx_u8)
{
	Std_ReturnType ret = E_NOT_OK;
	uint8 txIdx_u8 = CanAAM_InGetTxPduIdxByType(channelIdx_u8, CANAAM_PDU_TYPE_AUTH_STATE_E);

	if((TRUE != CanAAM_CheckEcuModeIsFactoryMode())&&
	   (CANAAM_CHECK_TRANSMIT_PDU_FLAG_INVALID(channelIdx_u8, txIdx_u8))&&
	   (CANAAM_AUTH_STATE_AUTHORIZED_SUCCESSED > CANAAM_GET_AUTH_STATE(channelIdx_u8)))
	{
		ret = E_OK;
	}
	return ret;
}
/***********************************************************************************************************************
** Function Name	: CanAAM_InErrorCodeHandle
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Init
***********************************************************************************************************************/
void CanAAM_InAuthSequenceHandle(CanAAM_ChannelIdType channelIdx_u8)
{
	if(	(CANAAM_IN_GET_AUTH_PROC(channelIdx_u8) <= CanAAM_AuthStateIdle_e)&&
		(CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b))
	{
		if(TRUE == CanAAM_InCheckOtherChannelInAuthProcessing(channelIdx_u8))
		{
			/*invalid Cmd*/
			CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b = FALSE;
			CANAAM_IN_SET_ERR_CODE(channelIdx_u8, CANAAM_AUTH_ERRCODE_CONDITION_CHECK_FAIL);
		}
		else if(CANAAM_AUTH_MSG_DATA(channelIdx_u8).Cmd_u8 == CANAAM_REQ_MSG_AUTHDATA1_CMD_VALUE)
		{
			/*invalid Cmd*/
			CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b = FALSE;
			CANAAM_IN_SET_ERR_CODE(channelIdx_u8, CANAAM_AUTH_ERRCODE_AUTH_DATA_REQ_SEQUENCE_ERR);
		}
		else
		{
			/* MISRA: intentionally empty */
		}
		
	}
	else
	{
		/* MISRA: intentionally empty */
	}

	/* Check if authentication is not in keep-alive state yet */
	if(CANAAM_IN_GET_AUTH_PROC(channelIdx_u8) < CanAAM_AuthStateKeepActiveSession_e)
	{
		/* Check if session alive message is received prematurely */
		if(CANAAM_SESS_ALIVE_MSG_DATA(channelIdx_u8).RxFlg_b)
		{
			/* Inappropriate session alive message received, set sequence error */
			CANAAM_SESS_ALIVE_MSG_DATA(channelIdx_u8).RxFlg_b = FALSE;
			CANAAM_IN_SET_ERR_CODE(channelIdx_u8, CANAAM_AUTH_ERRCODE_SES_HOLD_REQ_SEQUENCE_ERR);
		}
		else
		{
			/* MISRA: intentionally empty */
		}
		/* Check if tester timeout error messages are received */
		if((CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b)&&
			((CANAAM_AUTH_MSG_DATA(channelIdx_u8).Cmd_u8 == CANAAM_TESTER_AUTH_ERRCODE_RX_AUTH_DATA1_TIMEOUT)||
			(CANAAM_AUTH_MSG_DATA(channelIdx_u8).Cmd_u8 == CANAAM_TESTER_AUTH_ERRCODE_RX_RANDOM2_DATA_TIMEOUT)||
			(CANAAM_AUTH_MSG_DATA(channelIdx_u8).Cmd_u8 == CANAAM_TESTER_AUTH_ERRCODE_RX_AUTH_DATA2_TIMEOUT)))
		{
			/* Tester timeout error received, reset authentication process */
			CANAAM_AUTH_MSG_DATA(channelIdx_u8).RxFlg_b = FALSE;
			CanAAM_InResetAuthPro(channelIdx_u8);
		}
		else
		{
			/* MISRA: intentionally empty */
		}
	}
}
/***********************************************************************************************************************
** Function Name	: CanAAM_InErrorCodeHandle
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Init
***********************************************************************************************************************/
void CanAAM_InAuthErrorCodeHandle(CanAAM_ChannelIdType channelIdx_u8)
{
	uint8*  PduBuf_Pt8;
	uint8   txIdx_u8;
	txIdx_u8 		= CanAAM_InGetTxPduIdxByType(channelIdx_u8, CANAAM_PDU_TYPE_AUTH_RES_CON_E);
	/* Check if any authentication error occurred */
	if(CANAAM_HANDLE_INFO(channelIdx_u8).AuthProInfo_tst.AuthErrCode_u8 != CANAAM_AUTH_ERRCODE_NO_ERR)
	{
		/* Prepare error response message */
		PduBuf_Pt8    = CANAAM_AUTH_RES_BUF(channelIdx_u8);
		/*Prepare Transmit data */
		PduBuf_Pt8[0U] = CANAAM_HANDLE_INFO(channelIdx_u8).AuthProInfo_tst.AuthErrCode_u8;
		CanAAM_InPadingBuf(&PduBuf_Pt8[1U],0U,7U);
		/* Trigger error response message */
		CanAAM_InTriggerResultMsg(channelIdx_u8, txIdx_u8,PduBuf_Pt8);
		/* Reset authentication process after error */
		CanAAM_InResetAuthPro(channelIdx_u8);

	}
	else
	{
		/* MISRA: intentionally empty */
	}
}

/***********************************************************************************************************************
** Function Name	: CanAAM_Init
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Init
***********************************************************************************************************************/
void CanAAM_InMsgInitTxRam(void)
{
	uint8 chLoop_u8;
	uint8 pduLoop_u8;
	for(chLoop_u8 = 0U; chLoop_u8 < CANAAM_MAX_CHANNEL_NUMBER; chLoop_u8++)
	{
		CanAAM_TxPduHandleType* TxPduHan_lpst = CANAAM_HANDLE_INFO(chLoop_u8).PduHandle_tst.TxPdu_tst;
		for(pduLoop_u8 = 0U; pduLoop_u8 < CANAAM_TX_PDU_PER_CHANNEL; pduLoop_u8++)
		{
			TxPduHan_lpst[pduLoop_u8].CycCnt_u16 		= 0U;
			TxPduHan_lpst[pduLoop_u8].TriggerTime_u8 	= 0U;
		}
	}

}

/***********************************************************************************************************************
** Function Name	: CanAAM_InMsgInitRxRam
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Init
***********************************************************************************************************************/
void CanAAM_InMsgInitRxRam(void)
{
	uint8 chLoop_u8;
	uint8 rxIdx_u8;

	for(chLoop_u8 = 0U; chLoop_u8 < CANAAM_MAX_CHANNEL_NUMBER; chLoop_u8++)
	{
		CanAAM_RxPduHandleType* RxPduHan_lpst = CANAAM_HANDLE_INFO(chLoop_u8).PduHandle_tst.RxPdu_tst;
		CanAAM_RxAuthData1MsgDataType* AuthMsg_lpst = &CANAAM_AUTH_MSG(chLoop_u8);
		CanAAM_RxSessAliveMsgDataType* SessMsg_lpst = &CANAAM_SESS_MSG(chLoop_u8);

		/* Rx index 0: ReqCon */
		rxIdx_u8 = CanAAM_InGetRxPduIdxByType(chLoop_u8, CANAAM_PDU_TYPE_AUTH_REQ_CON_E);
		AuthMsg_lpst->RxFlg_b = FALSE;
		RxPduHan_lpst[rxIdx_u8].PollRxFlg_pb = &AuthMsg_lpst->RxFlg_b;
		RxPduHan_lpst[rxIdx_u8].DataRam_pu8  = &AuthMsg_lpst->Cmd_u8;

		/* Rx index 1: SessAlive */
		rxIdx_u8 = CanAAM_InGetRxPduIdxByType(chLoop_u8, CANAAM_PDU_TYPE_AUTH_SESS_ALIVE_E);
		SessMsg_lpst->RxFlg_b = FALSE;
		RxPduHan_lpst[rxIdx_u8].PollRxFlg_pb = &SessMsg_lpst->RxFlg_b;
		RxPduHan_lpst[rxIdx_u8].DataRam_pu8  = &SessMsg_lpst->Cmd_u8;
	}
}
/***********************************************************************************************************************
** Function Name	: CanAAM_Init
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Init
***********************************************************************************************************************/
void CanAAM_Init(void)
{
	uint8 ChLoop_u8;
	/* Initialize authentication state for all channels */
	for(ChLoop_u8 = 0U; ChLoop_u8 < CANAAM_MAX_CHANNEL_NUMBER; ChLoop_u8++)
	{
		/* Set mode to uninitialized */
		CANAAM_HANDLE_INFO(ChLoop_u8).Mode_te = CanAAM_ModeUinit_e;
		/* Set initial authentication state to unauthorized */
		CANAAM_HANDLE_INFO(ChLoop_u8).AuthProInfo_tst.AuthState_u8  = CANAAM_AUTH_STATE_UNAUTHORIZED;
		/* Clear error code */
		CANAAM_HANDLE_INFO(ChLoop_u8).AuthProInfo_tst.AuthErrCode_u8 = CANAAM_AUTH_ERRCODE_NO_ERR;
		/* Set authentication process state to idle */
		CANAAM_HANDLE_INFO(ChLoop_u8).AuthProInfo_tst.AuthProState_te = CanAAM_AuthStateIdle_e;
		/* Clear monitoring timer */
		CANAAM_HANDLE_INFO(ChLoop_u8).MonitorTime_u16 = 0U;
	}
	/* Initialize message RAM buffer */
	CanAAM_InMsgInitRxRam();
	CanAAM_InMsgInitTxRam();

}
/***********************************************************************************************************************
** Function Name	: CanAAM_AnyPduRxIndication
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: Mailbox:    NetworkId
** 					  PduInfoPtr: Pdu Info
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
void CanAAM_AnyPduRxIndication(const Can_HwType * Mailbox, const PduInfoType * PduInfoPtr)
{

	uint8 Loop_u8;
	uint8 TxIdx_u8;
	CanAAM_ChannelIdType Ch_u8;
	/*Customer mode or */
	if(TRUE == CanAAM_InGetChannelIdxByBusId(Mailbox->ControllerId, &Ch_u8))
	{
		if(E_OK == CanAAM_InCheckTriggerAuthStateMsgCondition(Ch_u8))
		{
			/* Fitter Pdu */
			for(Loop_u8 = 0U; Loop_u8 < CANAAM_CANID_FITTER_MAX_NUMBER; Loop_u8++)
			{
				if(CanAAM_ChannelCfg_lcatst[Ch_u8].CanIdFitter_au32[Loop_u8] == (Mailbox->CanId & CANAAM_CANID_PRV_MSB_BIT_RESET))
				{
					break;
				}
				else
				{
					/* MISRA: intentionally empty */
				}
			}

			if(Loop_u8 == CANAAM_CANID_FITTER_MAX_NUMBER)
			{
				/* Set transmit time */
				TxIdx_u8 = CanAAM_InGetTxPduIdxByType(Ch_u8, CANAAM_PDU_TYPE_AUTH_STATE_E);
				CanAAM_InTriggerMsg(Ch_u8, TxIdx_u8);
			}
			else
			{
				/* MISRA: intentionally empty */
			}
		}
		else
		{
			/* MISRA: intentionally empty */
		}
	}
}
/***********************************************************************************************************************
** Function Name	: CanAAM_GetAuthorizedState
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
uint8 CanAAM_GetAuthorizedState(uint8 ChannelIdx_u8)
{
	uint8 AuthState_u8 = CANAAM_AUTH_STATE_UNAUTHORIZED;
   if (ChannelIdx_u8 >= CANAAM_MAX_CHANNEL_NUMBER)
   {
	   /* Invalid channel index, return unauthorized state */
   }
   else
   {
	   /* Return current authentication state for the specified channel */
	   AuthState_u8 = CANAAM_HANDLE_INFO(ChannelIdx_u8).AuthProInfo_tst.AuthState_u8;
   }
   return AuthState_u8;
}
/***********************************************************************************************************************
** Function Name	: ComCallBack_GWAuthState_0x8E_DBUS
** Parameter[in]	: id: Pdu Id
** 					  const PduInfoType * ptr: Pdu data
** Parameter[out]	: None
** Return Value	  	: None
** Note				: None
** Description		: This API is
***********************************************************************************************************************/
void CanAAM_RxIndication(PduIdType Id,const PduInfoType * Ptr)
{
	CanAAM_ChannelIdType Ch_u8;
	uint8 RxIdx_u8;
	CanAAM_RxPduHandleType* RxHandle_pst;
	uint8* DataBuf_pu8;

	if((FALSE == CanAAM_CheckEcuModeIsFactoryMode())&&
	(TRUE == CanAAM_InGetChannelAndRxIndex(Id, &Ch_u8, &RxIdx_u8)))
	{
		RxHandle_pst = &CANAAM_HANDLE_INFO(Ch_u8).PduHandle_tst.RxPdu_tst[RxIdx_u8];
		DataBuf_pu8 = RxHandle_pst->TDataRam_au8;
		if(RxHandle_pst->IsrRxFlg_b == FALSE)
		{
			/*Copy Data */
			Gp_Lib_MemCopy8(DataBuf_pu8,Ptr->SduDataPtr,Ptr->SduLength);
			RxHandle_pst->IsrRxFlg_b = TRUE;
		}
	}
	else
	{

	}

}

/***********************************************************************************************************************
** Function Name	: CanAAM_TxConfirmation
** Parameter[in]	: id: Pdu Id
** 					  const PduInfoType * ptr: Pdu data
** Parameter[out]	: None
** Return Value	  	: None
** Note				: None
** Description		: This API is
***********************************************************************************************************************/
void CanAAM_TxConfirmation(PduIdType TxPduId, Std_ReturnType Result)
{

}


/***********************************************************************************************************************
** Function Name	: CanAAM_MainFunction
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
void CanAAM_MainFunction(void)
{
	uint8 ChLoop_u8;
	if(FALSE == CanAAM_CheckEcuModeIsFactoryMode())
	{
		for(ChLoop_u8 = 0U; ChLoop_u8 < CANAAM_MAX_CHANNEL_NUMBER; ChLoop_u8++)
		{
			CanAAM_InMonitorTime(ChLoop_u8);
			CanAAM_InPollingReceviedPdu(ChLoop_u8);
			CanAAM_InAuthSequenceHandle(ChLoop_u8);
			if(CanAAM_InAuthProcFunc[CANAAM_HANDLE_INFO(ChLoop_u8).AuthProInfo_tst.AuthProState_te] != NULL_PTR)
			{
				CanAAM_InAuthProcFunc[CANAAM_HANDLE_INFO(ChLoop_u8).AuthProInfo_tst.AuthProState_te](ChLoop_u8);
			}
			CanAAM_InAuthErrorCodeHandle(ChLoop_u8);
			CanAAM_InPollingTransmitPdu(ChLoop_u8);
		}
	}
	else
	{
		/* MISRA: intentionally empty */
	}
	/*Test*/
	CanAAM_TestMainFunction();

}
#define CANAAM_CODE_STOP
#include "CanAAM_MemMap.h"

/***********************************************************************************************************************
* ArchiVer History:
V1
This module manages Can Authoried and Access
***********************************************************************************************************************/

/***********************************************************************************************************************
* FcVer History:
1.0.0:
2025.12.20: initialization version
1.0.1:
2026.02.02: delete FisrtSessionAliveCheck step.
1.0.2
2026.02.04: Custmer req: during CanAAM_InAuthStateWaitFinalAuthResult, monitor timeout(500ms) , 
			direct reset state, no response.
1.0.3:
2026.03.04: Added multi-channel support and arbitration feature.

***********************************************************************************************************************/


