#ifndef CANAAM_MEMMAP_H_
#define CANAAM_MEMMAP_H_

#define CANAAM_MEMMAP_ERROR


#if defined CANAAM_CLEAR_FAR_DATA_ALIGN4_START
    #pragma section farbss "ClearFarData.Align4.CanAAM"
    #pragma default_near_size 0
    #pragma clear
    #pragma align 4
    #undef CANAAM_MEMMAP_ERROR
    #undef CANAAM_CLEAR_FAR_DATA_ALIGN4_START

#elif defined CANAAM_CLEAR_FAR_DATA_ALIGN4_STOP
    #pragma align restore
    #pragma clear restore
    #pragma default_near_size restore
    #pragma section farbss restore
    #undef CANAAM_MEMMAP_ERROR
    #undef CANAAM_CLEAR_FAR_DATA_ALIGN4_STOP

#elif defined CANAAM_CODE_START
    #pragma section code "Code.CanAAM"
    #undef CANAAM_MEMMAP_ERROR
    #undef CANAAM_CODE_START

#elif defined CANAAM_CODE_STOP
    #pragma section code restore
    #undef CANAAM_MEMMAP_ERROR
    #undef CANAAM_CODE_STOP

#elif defined CANAAM_COMPILER_OPTIMIZE_START
    /* OPTIMIZATION INSTRUCTIONS BY ENGINEER */
    #undef CANAAM_MEMMAP_ERROR
    #undef CANAAM_COMPILER_OPTIMIZE_START

#elif defined CANAAM_COMPILER_OPTIMIZE_STOP
    /* OPTIMIZATION INSTRUCTIONS BY ENGINEER */
    #undef CANAAM_MEMMAP_ERROR
    #undef CANAAM_COMPILER_OPTIMIZE_STOP

#elif defined CANAAM_CONST_FAR_DATA_ALIGN4_START
    #pragma section farrom "ConstFarData.Align4.CanAAM"
    #pragma default_near_size 0
    #pragma align 4
    #undef CANAAM_MEMMAP_ERROR
    #undef CANAAM_CONST_FAR_DATA_ALIGN4_START

#elif defined CANAAM_CONST_FAR_DATA_ALIGN4_STOP
    #pragma align restore
    #pragma default_near_size restore
    #pragma section farrom restore
    #undef CANAAM_MEMMAP_ERROR
    #undef CANAAM_CONST_FAR_DATA_ALIGN4_STOP

#elif defined CANAAM_INIT_FAR_DATA_ALIGN4_START
    #pragma section fardata "InitFarData.Align4.CanAAM"
    #pragma default_near_size 0
    #pragma align 4
    #undef CANAAM_MEMMAP_ERROR
    #undef CANAAM_INIT_FAR_DATA_ALIGN4_START

#elif defined CANAAM_INIT_FAR_DATA_ALIGN4_STOP
    #pragma align restore
    #pragma default_near_size restore
    #pragma section fardata restore
    #undef CANAAM_MEMMAP_ERROR
    #undef CANAAM_INIT_FAR_DATA_ALIGN4_STOP

#endif

#if defined CANAAM_MEMMAP_ERROR
    #error "Wrong pragma command in Gp_QsM_MemMap.h"
#endif

#undef CANAAM_MEMMAP_H_
#endif
