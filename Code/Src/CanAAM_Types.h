/***********************************************************************************************************************
**--------------------------------------------------------------------------------------------------------------------**
** Copyright (c) 2020 by G-Pulse.		All rights reserved.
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
* FcVeri____: 1.0.1
* Author____: nixianyin
**
**--------------------------------------------------------------------------------------------------------------------**
** MAY BE CHANGED BY USER [Yes/No]: No
**--------------------------------------------------------------------------------------------------------------------**
** DESCRIPTION:
** GP_MEMM driver Types header
***********************************************************************************************************************/
#ifndef CANAAM_TYPES_H_
#define CANAAM_TYPES_H_

#include "Std_Types.h"

/***********************************************************************************************************************
**                        				Other Header File Inclusion                    								  **
***********************************************************************************************************************/
#include "Can_GeneralTypes.h"

/***********************************************************************************************************************
**                        				Macro Definition                        								      **
***********************************************************************************************************************/

/***********************************************************************************************************************
**                        				Other Header File Inclusion                    								  **
***********************************************************************************************************************/
#include "CanAAM_Cfg.h"
/***********************************************************************************************************************
**                        				Macro Definition                        								      **
***********************************************************************************************************************/
#define CANAAM_UNUSED_PARAMETER(VariableName)		(void)(VariableName)
#define CANAAM_NULL_PTR							((void *) 0)

#ifndef CANAAM_INLINE_
#if defined __TASKING__
#define CANAAM_INLINE_		static inline
#elif defined __HIGHTEC__
#define CANAAM_INLINE_		static inline __attribute__	((always_inline))
#endif
#endif

#ifndef CANAAM_STATIC_
#define CANAAM_STATIC_		static
#endif

#define CANAAM_AUTH_STATE_MASK  				(0x03U)

#define CANAAM_AUTH_STATE_UNAUTHORIZED			(0x00U)
#define CANAAM_AUTH_STATE_AUTHORIZED_FAIL		(0x01U)
#define CANAAM_AUTH_STATE_AUTHORING				(0x11U)
#define CANAAM_AUTH_STATE_AUTHORIZED_SUCCESSED	(0x02U)

/*BuffSize*/
#define CANAAM_MSG_BUFF_SIZE  	(0x8U)

/*301*/
#define CANAAM_REQ_MSG_CMD_POS			   	(0x0U)
#define CANAAM_REQ_MSG_DATA_POS			   	(0x2U)
#define CANAAM_AUTH_REQ_MSG_DATA_LEN		(0x6U)

/*351*/
#define CANAAM_AUTH_RESMSG_CMD_POS			   	(0x0U)
#define CANAAM_AUTH_RESMSG_DATA_POS			   	(0x2U)

#define CANAAM_REQ_MSG_REQ_CON_CMD_VALUE   	(0x80U)
#define CANAAM_REQ_MSG_AUTHDATA1_CMD_VALUE  (0x89U)
#define CANAAM_REQ_MSG_ATHU_SUC_CMD_VALUE   (0x11U)
#define CANAAM_REQ_MSG_ABORT_CON_CMD_VALUE      (0x12U)
#define CANAAM_REQ_MSG_GW_CMD_VALUE  			(0x21U)
/*Sub Cmd*/
#define CANAAM_REQ_MSG_GW_SUB_CMD_STOP_ROUTE_VALUE  			(0x0U)
#define CANAAM_REQ_MSG_GW_SUB_CMD_START_ROUTE_VALUE  			(0x1U)
/*303*/
#define CANAAM_REQ_MSG_KEEP_ALIVE_CMD_VALUE (0x85U)
/*351*/
#define CANAAM_RES_MSG_UNCON_CMD_VALUE   	(0x80U)
#define CANAAM_RES_MSG_ATHU_SUC_CMD_VALUE   (0x81U)
#define CANAAM_RES_MSG_DISCON_CMD_VALUE   	(0x12U)
#define CANAAM_RES_MSG_GW_CMD_VALUE   			(0x21U)

/*CANAAM_AUTH_NEGATIVE_CODE*/
#define CANAAM_AUTH_ERRCODE_NO_ERR          			(0x00U)
#define CANAAM_AUTH_ERRCODE_CONDITION_CHECK_FAIL    	(0x10U)
#define CANAAM_AUTH_ERRCODE_CNT_CHECK_FAIL    			(0x19U)
#define CANAAM_AUTH_ERRCODE_AUTH_DATA_REQ_SEQUENCE_ERR  (0x1AU)
#define CANAAM_AUTH_ERRCODE_SES_HOLD_REQ_SEQUENCE_ERR   (0x1BU)
#define CANAAM_AUTH_ERRCODE_AUTH_DATA_INVALID		  	(0x1CU)
#define CANAAM_AUTH_ERRCODE_AUTH_DATA_REQ_TIMEOUT		(0x1DU)
#define CANAAM_AUTH_ERRCODE_GET_RANDOM_DATA_REQ_TIMEOUT	(0x1DU)
#define CANAAM_AUTH_ERRCODE_SES_HOLD_REQ_TIMEOUT		(0x1EU)
#define CANAAM_AUTH_ERRCODE_MAC_CHECK_FAIL				(0x1FU)

#define CANAAM_TESTER_AUTH_ERRCODE_RX_AUTH_DATA1_TIMEOUT	(0x1CU)
#define CANAAM_TESTER_AUTH_ERRCODE_RX_RANDOM2_DATA_TIMEOUT	(0x1DU)
#define CANAAM_TESTER_AUTH_ERRCODE_RX_AUTH_DATA2_TIMEOUT	(0x1EU)


/*TimeOut*/
#define CANAAM_AUTH_T0_TIMEOUT                   (10000)
#define CANAAM_AUTH_T1_TIMEOUT                   (100)
#define CANAAM_AUTH_T2_TIMEOUT                   (500)
#define CANAAM_AUTH_KEEPALIVE_TIMEOUT            (10000)

/*PADDING VALUE */
#define CANAAM_ALIVE_MSG_PADDING_VALUE           (0x0BU)

#define CANAAM_AES_ECB_DATA_LENGTH               (0x10U)
#define CANAAM_AES_RAMKEY_LENGTH                 (0x10U)


/*Tx PDU Index */
#define CANAAM_TX_PDU_PER_CHANNEL           (2U)
/*Rx PDU Index */
#define CANAAM_RX_PDU_PER_CHANNEL           (2U)
/***********************************************************************************************************************
**										Typedef Definition															  **
***********************************************************************************************************************/
/*TDB-B*/
typedef uint8   CanAAM_ChannelIdType; /* channel identifier */
typedef	uint8	CanAAM_ReturnType;    /* return type */
typedef	uint32	CanAAM_ModuleIdType;  /* module id,report to systerm  */
typedef	uint8	CanAAM_ErrIdType;     /* error type id for report error */
typedef boolean (*CanAAM_PduCalloutFuncPtrType)(PduIdType id,const PduInfoType * ptr);  /*MainFunction interface type*/
typedef void (*CanAAM_AuthProcFuncType)(CanAAM_ChannelIdType channelIdx_u8);

/*TDB-E*/

/*TDE-B*/
typedef enum
{
	CanAAM_AuthStateIdle_e = 0U,
	CanAAM_AuthStateGetRandomDataFromHsm_e,
	CanAAM_AuthStateCaliFirstAuthResult_e,
	CanAAM_AuthStateWaitAndCompare1stAuthResult_e,
	CanAAM_AuthStateCaliCounter_e,
	CanAAM_AuthStateCali2ndAuthDataAndResult_e,
	CanAAM_AuthStateWaitFinalAuthResult_e,
	CanAAM_AuthStateKeepActiveSession_e,
	CanAAM_AuthProcMaxNumber_e,
}CanAAM_AuthProStateType;              /*CanAAM mode precess type ,include many process */
/*TDE-E*/

/*TDE-B*/
typedef enum
{
	CanAAM_ModeUinit_e = 0U,
	CanAAM_ModeInit_e = 0U,
}CanAAM_ModeType;              /*CanAAM mode State type*/

/*TDE-E*/

/*TDE-B*/
typedef enum
{
	CANAAM_PDU_TYPE_AUTH_STATE_E = 0U,
	CANAAM_PDU_TYPE_AUTH_RES_CON_E,
	CANAAM_PDU_TYPE_AUTH_REQ_CON_E,
	CANAAM_PDU_TYPE_AUTH_SESS_ALIVE_E,
	CANAAM_PDU_TYPE_MAX_E
}CanAAM_PduType_te;
/*TDE-E*/

/*TDE-B*/

/*TDE-E*/

/*TDST-B*/
typedef struct
{
	CanAAM_AuthProStateType AuthProState_te;
	uint8 				    AuthState_u8;
	uint8 					AuthErrCode_u8;
}CanAAM_AuthProInfoType;              /*CanAAM mode State type*/
/*TDST-E*/

/*TDE-B*/
typedef struct
{
	uint16  CycCnt_u16;
	uint8   DataRam_au8[CANAAM_MSG_BUFF_SIZE];
	uint8   TriggerTime_u8;
}CanAAM_TxPduHandleType;              /*CanAAM Auth State type*/
/*TDE-E*/

/*TDE-B*/
typedef struct
{
	boolean* PollRxFlg_pb;
	uint8*   DataRam_pu8;
	boolean IsrRxFlg_b;
	uint8   TDataRam_au8[CANAAM_MSG_BUFF_SIZE];
}CanAAM_RxPduHandleType;              /*CanAAM Auth State type*/
/*TDE-E*/

/*TDE-B*/
typedef struct
{
    /* Per-channel PDU handles */
	CanAAM_TxPduHandleType TxPdu_tst[CANAAM_TX_PDU_PER_CHANNEL];
	CanAAM_RxPduHandleType RxPdu_tst[CANAAM_RX_PDU_PER_CHANNEL];
}CanAAM_PduHandleType;              /*CanAAM Auth State type*/
/*TDE-E*/


/*TDE-B*/
typedef struct
{
	CanAAM_ChannelIdType ChannelId_u8;
	uint8  PduLength_u8;
	CanAAM_PduType_te    PduType_en;
}CanAAM_RxPduCfgType;              /*CanAAM Auth State type*/
/*TDE-E*/



/*TDE-B*/
typedef struct
{
	CanAAM_PduCalloutFuncPtrType PduCalloutFunc_pf;
	CanAAM_PduType_te PduType_en;
	PduIdType 	PduId_u16;
	uint16 		CycTimeMs_u16;
	uint8 		TriggerTime_u8;
	uint8       PduLength_u8;
}CanAAM_PduExtTxCfgType;              /*Pdu level timeout/retry configuration*/
/*TDE-E*/

/*TDE-B*/
typedef struct
{
	PduIdType PduId_u16;
	CanAAM_PduType_te PduType_en;
	uint8 PduLength_u8;
}CanAAM_PduExtRxCfgType;              /*Pdu level timeout/retry configuration*/
/*TDE-E*/


/*TDE-B*/
typedef struct
{
	CanAAM_ChannelIdType   ChannelId_u8;
	uint32                 CanIdFitter_au32[CANAAM_CANID_FITTER_MAX_NUMBER];
	CanAAM_PduExtRxCfgType   RxPduCfg_ast[CANAAM_RX_PDU_PER_CHANNEL];
	CanAAM_PduExtTxCfgType   TxPduCfg_ast[CANAAM_TX_PDU_PER_CHANNEL];
}CanAAM_ChannelCfgType;              /*Channel level Pdu configuration*/
/*TDE-E*/


/*TDE-B*/
typedef struct
{
	uint16 MonitorTime_u16;
}CanAAM_AuthProTimeMonitorType;              /*CanAAM Auth State type*/
/*TDE-E*/


/*TDST-B*/
typedef struct
{
	CanAAM_ModeType 			Mode_te;
	CanAAM_AuthProInfoType  	AuthProInfo_tst;
	CanAAM_PduHandleType 	    PduHandle_tst;
	uint16 						MonitorTime_u16;
}CanAAM_HandleInfoType;
/*TDST-E*/

#endif /* CANAAM_TYPES_H_ */

/***********************************************************************************************************************
* FcVer History:
1.0.0:
2025.12.20: initialization version
***********************************************************************************************************************/

