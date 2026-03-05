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
* FcVeri____: 1.0.1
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
#include "Gp_SecMod.h"
#include "Cry_HsmTypes.h"
#include "Gp_Lib.h"
#include "Gp_DiagLib.h"

/***********************************************************************************************************************
**                        					  Macro Definition                        								  **
***********************************************************************************************************************/
typedef enum{
	CanAAM_Test_Idle_e,
	CanAAM_Auth1AesLoadKeyTest_e,
	CanAAM_Auth1AesTest_e,
	CanAAM_Auth2AesTest_e,
	CanAAM_SessAesTest_e,
	CanAAM_RamKeyTest_e,
}CanAAM_TestProType;

typedef struct
{
	uint8  KeyId_u8;
	uint32 SrcDataLen_u32;
	uint32 EncryptDataLen_u32;
	uint8  SrcRamData_au8[16U];
	uint8  EncryptRamData_au8[16U];
}CanAAM_AesRamDataType;

typedef struct{
	CanAAM_TestProType TestPro_te;
	CanAAM_AesRamDataType AesRam_ltst;
	uint8 LoadKeyRet_u8;
	uint8 AesRet_u8;
}CanAAM_TestProInfoType;


typedef struct
{
	uint8 EncryptDataLen_u8;
	uint8 SrcDataLen_u8;
	uint8 SrcData_au8[16U];
	uint8 RandomData2_au8[6U];
	uint8 EncryptAuthData1_au8[16U];
	uint8 EncryptAuthData2_au8[16U];
	uint8 EncryptSessData_au8[16U];
	uint8 EncryptMacData_au8[16U];
	uint8 RamKeyData_au8[16];
	uint8 RamKeyDataTest_au8[16];
}CanAAM_TestDemoAuthRamDataType;

/***********************************************************************************************************************
**                        					 Typedef Definition                        								  **
***********************************************************************************************************************/

/***********************************************************************************************************************
**                   					Static Local Variables Definition    						          		  **
***********************************************************************************************************************/
/*LV-B*/
#define CANAAM_CLEAR_FAR_DATA_ALIGN4_START
#include "CanAAM_MemMap.h"
/* CanAAM Switch information variable ,*/
#define CANAAM_CLEAR_FAR_DATA_ALIGN4_STOP
#include "CanAAM_MemMap.h"
/*LV-E*/

/*LV-B*/
#define CANAAM_CLEAR_FAR_DATA_ALIGN4_START
#include "CanAAM_MemMap.h"
CanAAM_TestProInfoType CanAAM_TestInfo;
CanAAM_TestDemoAuthRamDataType DemTest_ltst;
#define CANAAM_CLEAR_FAR_DATA_ALIGN4_STOP
#include "CanAAM_MemMap.h"
/*LV-E*/

/*LV-B*/
#define CANAAM_INIT_FAR_DATA_ALIGN4_START
#include "CanAAM_MemMap.h"
/*aes128 key*/
Cry_HsmAES128PlainKeyType 	Aes128_AuthPlainKey_ltst = {
		.Flag = CRY_HSM_PLAINKEY_FLAG_SYMMETRIC_KEY,
		.PlainKeyLen = 16u,
		.PlainKeyData = {0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33}
};

Cry_HsmAES128PlainKeyType 	Aes128_SessPlainKey_ltst = {
		.Flag = CRY_HSM_PLAINKEY_FLAG_SYMMETRIC_KEY,
		.PlainKeyLen = 16u,
		.PlainKeyData = {0xF9,0xFD,0x8F,0x28,0xAD,0x60,0xCF,0x8E,0x02,0x4E,0x36,0x2F,0x2F,0x8F,0xF0,0x45}
};



CanAAM_AesRamDataType CanAAM_Auth1_Test_ltst = 
{
	.KeyId_u8 		= CANAAM_REF_SECMODE_AES_KEYID,
	.SrcRamData_au8 = {0x01,0x02,0x03,0x04,0x05,0x06,0x01,0x01,0x01,0x01,0x07,0x08,0x09,0x0a,0x0b,0x0c},
	.SrcDataLen_u32     = 16U,
	.EncryptDataLen_u32	= 16U,
};
CanAAM_AesRamDataType CanAAM_Auth2_Test_ltst = 
{
	.KeyId_u8 		= CANAAM_REF_SECMODE_AES_KEYID,
	.SrcRamData_au8 = {0x07,0x08,0x09,0x0a,0x0b,0x0c,0x02,0x02,0x02,0x02,0x01,0x02,0x03,0x04,0x05,0x06},
	.SrcDataLen_u32     = 16U,
	.EncryptDataLen_u32	= 16U,
};
CanAAM_AesRamDataType CanAAM_Sess_Test_ltst = 
{
	.KeyId_u8 		= CANAAM_REF_SECMODE_SESS_ALIVE_AES_KEYID,
	.SrcRamData_au8 = {0x12,0x34,0x6F,0x90,0x6F,0x0B,0x0B,0x0B,0x0B,0x0B,0x0B,0x0B,0x0B,0x0B,0x0B,0x0B},
	.SrcDataLen_u32     = 16U,
	.EncryptDataLen_u32	= 16U,
};

CanAAM_AesRamDataType CanAAM_RamKey_Test_ltst = 
{
	.KeyId_u8 		= CANAAM_REF_SECMODE_SESS_ALIVE_AES_KEYID,
	.SrcRamData_au8 = {0x6b,0xc1,0xbe,0xe2,0x2e,0x40,0x9f,0x96,0xe9,0x3d,0x7e,0x11,0x73,0x93,0x17,0x2a},
	.SrcDataLen_u32     = 16U,
	.EncryptDataLen_u32	= 16U,
};

Cry_HsmAES128PlainKeyType 	Aes128_RamKey_ltst = {
		.Flag = CRY_HSM_PLAINKEY_FLAG_SYMMETRIC_KEY,
		.PlainKeyLen = 16u,
		.PlainKeyData = {0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa}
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
CanAAM_TestDemoAuthRamDataType CanAAM_TestDemoAuthRamData_ltst =
{
	.SrcData_au8 = {0x01,0x02,0x03,0x04,0x05,0x06,0x01,0x01,0x01,0x01,0x07,0x08,0x09,0x0a,0x0b,0x0c},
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
**                						Static Local Function Declaration    					        		      **
***********************************************************************************************************************/
#define CANAAM_CODE_START
#include "CanAAM_MemMap.h"


#define CANAAM_CODE_STOP
#include "CanAAM_MemMap.h"

#define CANAAM_CONST_FAR_DATA_ALIGN4_START
#include "CanAAM_MemMap.h"

#define CANAAM_CONST_FAR_DATA_ALIGN4_STOP
#include "CanAAM_MemMap.h"



/***********************************************************************************************************************
**                        					  Macro Definition                        								  **
***********************************************************************************************************************/
/***********************************************************************************************************************
**                 							  Function Source Code          					  		              **
***********************************************************************************************************************/
#define CANAAM_CODE_START
#include "CanAAM_MemMap.h"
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
Std_ReturnType CanAAM_TestAesEcbEncrypt (uint32 jobkeyId_u32,
									 uint8  *SrcData_pu8,
									 uint32 SrcDataLen_u32,
									 uint8  *EncryData_pu8,
									 uint32 *EncryDataLen_pu32)
{
	Std_ReturnType  Ret_u8 = E_NOT_OK;

	Ret_u8 = Gp_SecMod_AesEncrypt(jobkeyId_u32,NULL_PTR,0U,
			SrcData_pu8,SrcDataLen_u32,
			EncryData_pu8,EncryDataLen_pu32,
			HSM_AES_MODE_ECB,GP_SECMOD_SINGLECALL_e);
	return Ret_u8;
}
/***********************************************************************************************************************
** Function Name	: CanAAM_TestMainFunction
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/

void CanAAM_TestMainFunction(void)
{
	switch(CanAAM_TestInfo.TestPro_te)
	{
		case CanAAM_Auth1AesLoadKeyTest_e:
		{
			//Gp_Lib_MemCopy8(CanAAM_AuthRamData.SrcRamData2_au8,CanAAM_AuthRamData.RandomData1_au8,6U);
			CanAAM_TestInfo.LoadKeyRet_u8 == Gp_SecMod_LoadKey(CANAAM_REF_SECMODE_AES_KEYID,01u,
														(uint8*)&Aes128_AuthPlainKey_ltst,
														CRY_HSM_AES128_KEYDATALEN);
			CanAAM_TestInfo.TestPro_te = CanAAM_Test_Idle_e;
			break;
		}
		case CanAAM_Auth1AesTest_e:
		{
			//Gp_Lib_MemCopy8(CanAAM_AuthRamData.SrcRamData2_au8,CanAAM_AuthRamData.RandomData1_au8,6U);
			CanAAM_TestInfo.AesRet_u8 = CanAAM_TestAesEcbEncrypt(CanAAM_Auth1_Test_ltst.KeyId_u8,
										CanAAM_Auth1_Test_ltst.SrcRamData_au8,
										CanAAM_Auth1_Test_ltst.SrcDataLen_u32,
										CanAAM_Auth1_Test_ltst.EncryptRamData_au8,
										&CanAAM_Auth1_Test_ltst.EncryptDataLen_u32);
			CanAAM_TestInfo.TestPro_te = CanAAM_Test_Idle_e;
			break;
		}
		case CanAAM_Auth2AesTest_e:
		{
			//Gp_Lib_MemCopy8(CanAAM_AuthRamData.SrcRamData2_au8,CanAAM_AuthRamData.RandomData1_au8,6U);
			CanAAM_TestInfo.AesRet_u8 = CanAAM_TestAesEcbEncrypt(CanAAM_Auth2_Test_ltst.KeyId_u8,
										CanAAM_Auth2_Test_ltst.SrcRamData_au8,
										CanAAM_Auth2_Test_ltst.SrcDataLen_u32,
										CanAAM_Auth2_Test_ltst.EncryptRamData_au8,
										&CanAAM_Auth2_Test_ltst.EncryptDataLen_u32);
			CanAAM_TestInfo.TestPro_te = CanAAM_Test_Idle_e;
			break;
		}
		case CanAAM_SessAesTest_e:
		{
			//Gp_Lib_MemCopy8(CanAAM_AuthRamData.SrcRamData2_au8,CanAAM_AuthRamData.RandomData1_au8,6U);
			CanAAM_TestInfo.LoadKeyRet_u8 == Gp_SecMod_LoadKey(CanAAM_Sess_Test_ltst.KeyId_u8,01u,
														(uint8*)&Aes128_SessPlainKey_ltst.PlainKeyData,
														16U);
			CanAAM_TestInfo.AesRet_u8 = CanAAM_TestAesEcbEncrypt(CanAAM_Sess_Test_ltst.KeyId_u8,
										CanAAM_Sess_Test_ltst.SrcRamData_au8,
										CanAAM_Sess_Test_ltst.SrcDataLen_u32,
										CanAAM_Sess_Test_ltst.EncryptRamData_au8,
										&CanAAM_Sess_Test_ltst.EncryptDataLen_u32);
			CanAAM_TestInfo.TestPro_te = CanAAM_Test_Idle_e;
			break;
		}
		case 	CanAAM_RamKeyTest_e:
		{
			//Gp_Lib_MemCopy8(CanAAM_AuthRamData.SrcRamData2_au8,CanAAM_AuthRamData.RandomData1_au8,6U);
			CanAAM_TestInfo.LoadKeyRet_u8 == Gp_SecMod_LoadKey(CanAAM_RamKey_Test_ltst.KeyId_u8,01u,
														(uint8*)&Aes128_RamKey_ltst.PlainKeyData,
														16U);
			CanAAM_TestInfo.AesRet_u8 = CanAAM_TestAesEcbEncrypt(CanAAM_RamKey_Test_ltst.KeyId_u8,
										CanAAM_RamKey_Test_ltst.SrcRamData_au8,
										CanAAM_RamKey_Test_ltst.SrcDataLen_u32,
										CanAAM_RamKey_Test_ltst.EncryptRamData_au8,
										&CanAAM_RamKey_Test_ltst.EncryptDataLen_u32);
			CanAAM_TestInfo.TestPro_te = CanAAM_Test_Idle_e;
			break;
		}
	}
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
***********************************************************************************************************************/


