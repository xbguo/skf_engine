#include "skf.h"
#include "../skf_wrapper/skf_ext.h"
#include <stdio.h>


#define RED_TEXT(TEXT) "\033[1;31m"TEXT"\033[0m"
#define GREEN_TEXT(TEXT) "\033[1;32m"TEXT"\033[0m"
#define YELLO_TEXT(TEXT) "\033[1;33m"TEXT"\033[0m"

#define PRINT_RED(FMT,...) printf(RED_TEXT(FMT),__VA_ARGS__)
#define PRINT_GRN(FMT,...) printf(GREEN_TEXT(FMT),__VA_ARGS__)
#define PRINT_YLO(FMT,...) printf(YELLO_TEXT(FMT),__VA_ARGS__)

BOOL isDumpInfo = TRUE;

void dump_null_seperator_buf(const char *prefix, char *buf, int len)
{
    char *start = buf;
    char * end = buf;
    char *last = buf + len;
    int index = 0;
    while(start < last && *start != '\0')
    {
        while(*end != '\0' && end < last) ++end;
        printf("%s[%d]: %s\n",prefix, index, start);
        ++end;
        start = end;
        ++index;
    }
    return;
}

void dump_ukey_dev_info(const char *prefix, const DEVINFO *info)
{
    printf("%s.Manufacturer: %s\n",prefix, info->Manufacturer);
    printf("%s.Issuer: %s\n",prefix, info->Issuer);
    printf("%s.Label: %s\n",prefix, info->Label);
    printf("%s.SerialNumber: %s\n",prefix, info->SerialNumber);
    printf("%s.AlgSymCap: %08X\n",prefix, (unsigned int)info->AlgSymCap);
    printf("%s.AlgAsymCap: %08X\n",prefix, (unsigned int)info->AlgAsymCap);
    printf("%s.AlgHashCap: %08X\n",prefix, (unsigned int)info->AlgHashCap);
    return;
}

void dump_file_attr(const char *prefix, const FILEATTRIBUTE *attr)
{
    printf("%s.FileName: %s\n",prefix, attr->FileName);
    printf("%s.FileSize: %u\n",prefix, (unsigned int)attr->FileSize);
    printf("%s.ReadRights: %u\n",prefix, (unsigned int)attr->ReadRights);
    printf("%s.WriteRights: %u\n",prefix, (unsigned int)attr->WriteRights);
    return;
}

void dump_rsa_private_key(const char *prefix, RSAPRIVATEKEYBLOB *priKey)
{
    printf("%s.AlgID: %u\n",prefix,(unsigned int)priKey->AlgID);
    printf("%s.BitLen: %u\n",prefix,(unsigned int)priKey->BitLen);
    printf("%s.Modulus:",prefix);
    for(int i = 0; i < sizeof(priKey->Modulus); ++i)
    {
        if(i % 32 == 0) printf("\n\t\t");
        printf("%02x ", priKey->Modulus[i]);
    }
    printf("\n%s.PublicExponent:",prefix);
    for(int i = 0; i < sizeof(priKey->PublicExponent); ++i)
    {
        if(i % 32 == 0) printf("\n\t\t");
        printf("%02x ", priKey->PublicExponent[i]);
    }
    printf("\n%s.PrivateExponent:",prefix);
    for(int i = 0; i < sizeof(priKey->PrivateExponent); ++i)
    {
        if(i % 32 == 0) printf("\n\t\t");
        printf("%02x ", priKey->PrivateExponent[i]);
    }
    printf("\n%s.Prime1:",prefix);
    for(int i = 0; i < sizeof(priKey->Prime1); ++i)
    {
        if(i % 32 == 0) printf("\n\t\t");
        printf("%02x ", priKey->Prime1[i]);
    } 
    printf("\n%s.Prime2:",prefix);
    for(int i = 0; i < sizeof(priKey->Prime2); ++i)
    {
        if(i % 32 == 0) printf("\n\t\t");
        printf("%02x ", priKey->Prime2[i]);
    }   
    printf("\n%s.Prime1Exponent:",prefix);
    for(int i = 0; i < sizeof(priKey->Prime1Exponent); ++i)
    {
        if(i % 32 == 0) printf("\n\t\t");
        printf("%02x ", priKey->Prime1Exponent[i]);
    }  
    printf("\n%s.Prime2Exponent:",prefix);
    for(int i = 0; i < sizeof(priKey->Prime2Exponent); ++i)
    {
        if(i % 32 == 0) printf("\n\t\t");
        printf("%02x ", priKey->Prime2Exponent[i]);
    }  
    printf("\n%s.Coefficient:",prefix);
    for(int i = 0; i < sizeof(priKey->Coefficient); ++i)
    {
        if(i % 32 == 0) printf("\n\t\t");
        printf("%02x ", priKey->Coefficient[i]);
    }
    printf("\n");
    return;
}


ULONG try_load_library()
{
    ULONG ret = SKF_LoadLibrary("mtoken_gm3000.dll");
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_LoadLibrary failed.\n");
        return FALSE;
    }
    PRINT_GRN("SKF_LoadLibrary check passed!\n");
    return TRUE;
}

ULONG try_device_manager(DEVHANDLE *dev_handle)
{
    ULONG len = 0;
    char *buf = NULL;
    ULONG ret = SKF_EnumDev(TRUE,(LPSTR)buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumDev 1 failed, err %08lX.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_EnumDev 1 check passed!\n");
    buf = (char *)malloc(len);
    if(buf == NULL)
    {
        PRINT_RED("Alloc memory for device name failed.\n");
        return FALSE;
    }
    ret = SKF_EnumDev(TRUE,(LPSTR)buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumDev 2 failed, err %08lX.\n", ret);
        free(buf);
        return FALSE;
    }
    PRINT_GRN("SKF_EnumDev 2 check passed!\n");
    if(isDumpInfo)
    {
        dump_null_seperator_buf("\tDEV",buf,len);
    }

    ULONG dev_state = 0;
    ret = SKF_GetDevState((LPSTR)buf,&dev_state);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GetDevState failed, err %08lX.\n", ret);
        free(buf);
        return FALSE;
    }
    PRINT_GRN("SKF_GetDevState check passed!\n");

    DEVHANDLE ukey_handle;
    ret = SKF_ConnectDev((LPSTR)buf, &ukey_handle);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_ConnectDev failed, err %08lX.\n", ret);
        free(buf);
        return FALSE;
    }
    PRINT_GRN("SKF_ConnectDev check passed!\n");
    DEVINFO ukey_info;
    ret = SKF_GetDevInfo(ukey_handle,&ukey_info);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GetDevInfo failed, err %08lX.\n", ret);
        free(buf);
        return FALSE;
    }
    free(buf);
    PRINT_GRN("SKF_GetDevInfo check passed!\n");
    if(isDumpInfo)
    {
        dump_ukey_dev_info("\tDEVINFO",&ukey_info);
    }

    if(dev_handle) *dev_handle = ukey_handle;

    PRINT_YLO("SKF_WaitForDevEvent check skipped!\n");
    PRINT_YLO("SKF_CancelWaitForDevEvent check skipped!\n");
    PRINT_YLO("SKF_DisConnectDev check skipped!\n");
    PRINT_YLO("SKF_SetLabel check skipped!\n");
    PRINT_YLO("SKF_LockDev check skipped!\n");
    PRINT_YLO("SKF_UnlockDev check skipped!\n");
    PRINT_YLO("SKF_Transmit check skipped!\n");

    return TRUE;
}

ULONG try_application_manger(DEVHANDLE dev_handle, HAPPLICATION *app_handle)
{
    ULONG len = 0;
    char *buf = NULL;
    ULONG  ret = SKF_EnumApplication(dev_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumApplication 1 failed, err %08lX.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_EnumApplication 1 check passed!\n");
    buf = malloc(len);
    if(buf == NULL)
    {
        PRINT_RED("Alloc memory for application name failed.\n");
        return FALSE;
    }
    ret = SKF_EnumApplication(dev_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumApplication 2 failed, err %08lX.\n", ret);
        free(buf);
        return FALSE;       
    }
    PRINT_GRN("SKF_EnumApplication 2 check passed!\n");
    if(isDumpInfo)
    {
        dump_null_seperator_buf("\tAPP",buf,len);
    }

    HAPPLICATION first_con_handle;
    ret = SKF_OpenApplication(dev_handle,(LPSTR)buf,&first_con_handle);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_OpenApplication failed, err %08lX.\n", ret);
        free(buf);
        return FALSE;
    }
    free(buf);
    PRINT_GRN("SKF_OpenApplication check passed!\n");

    if(app_handle) *app_handle = first_con_handle;

    PRINT_YLO("SKF_CreateApplication check skipped!\n");
    PRINT_YLO("SKF_DeleteApplication check skipped!\n");
    PRINT_YLO("SKF_CloseApplication check skipped!\n");

    return TRUE;
}

ULONG try_file_manager(HAPPLICATION app_handle)
{
    ULONG  len = 0;
    char *buf = NULL;
    ULONG ret = SKF_EnumFiles(app_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumFiles 1 failed, err %08lX.\n", ret);
        return FALSE;    
    }
    PRINT_GRN("SKF_EnumFiles 1 check passed!\n");
    buf = malloc(len);
    if(buf == NULL)
    {
        PRINT_RED("Alloc memory for file name failed.\n");
        return FALSE;
    }

    ret = SKF_EnumFiles(app_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumFiles 2 failed, err %08lX.\n", ret);
        free(buf);
        return FALSE;    
    }
    PRINT_GRN("SKF_EnumFiles 2 check passed!\n");
    if(isDumpInfo)
    {
        dump_null_seperator_buf("\tFILE",buf,len);
    }

    FILEATTRIBUTE file_attr;
    ret = SKF_GetFileInfo(app_handle,(LPSTR)buf,&file_attr);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GetFileInfo failed, err %08lX.\n", ret);
        free(buf);
        return FALSE;
    }
    PRINT_GRN("SKF_GetFileInfo check passed!\n");
    if(isDumpInfo)
    {
        dump_file_attr("\tFILE[0]",&file_attr);
    }
    free(buf);

    PRINT_YLO("SKF_CreateFile check skipped!\n");
    PRINT_YLO("SKF_DeleteFile check skipped!\n");
    PRINT_YLO("SKF_ReadFile check skipped!\n");
    PRINT_YLO("SKF_WriteFile check skipped!\n");

    return TRUE;
}


ULONG try_access_control(DEVHANDLE dev_handle, HAPPLICATION app_handle)
{
    ULONG maxRetryCount = 0;
    ULONG maxRemainRetryCount = 0;
    BOOL isDefaultPin = FALSE;
    ULONG ret = SKF_GetPINInfo(app_handle,ADMIN_TYPE,&maxRetryCount,&maxRemainRetryCount,&isDefaultPin);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GetPINInfo failed for Admin PIN, err %08lX.\n", ret);
    }
    else
    {
        PRINT_GRN("SKF_GetPINInfo for Admin PIN check passed!\n");
        if(isDumpInfo)
        {
            printf("\tAdminPIN.max = %u\n",(unsigned int)maxRetryCount);
            printf("\tAdminPIN.remain = %u\n",(unsigned int)maxRemainRetryCount);
            printf("\tAdminPIN.default = %d\n",(int)isDefaultPin);
        }
    }

    ret = SKF_GetPINInfo(app_handle,USER_TYPE,&maxRetryCount,&maxRemainRetryCount,&isDefaultPin);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GetPINInfo failed for User PIN, err %08X.\n", (unsigned int)ret);
    }
    else
    {
        PRINT_GRN("SKF_GetPINInfo for User PIN check passed!\n");
        if(isDumpInfo)
        {
            printf("\tUserPIN.max = %u\n",(unsigned int)maxRetryCount);
            printf("\tUserPIN.remain = %u\n",(unsigned int)maxRemainRetryCount);
            printf("\tUserPIN.default = %d\n",(int)isDefaultPin);
        }
    }
    ret = SKF_VerifyPIN(app_handle,USER_TYPE,"12345678", &maxRemainRetryCount);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_VerifyPIN failed, err %08lX.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_VerifyPIN check passed!\n");

    PRINT_YLO("SKF_ChangeDevAuthKey check skipped!\n");
    PRINT_YLO("SKF_DevAuth check skipped!\n");
    PRINT_YLO("SKF_ChangePIN check skipped!\n");
    PRINT_YLO("SKF_UnblockPIN check skipped!\n");
    PRINT_YLO("SKF_ClearSecureState check skipped!\n");

    return TRUE;
}

ULONG try_container_manager(DEVHANDLE dev_handle, HAPPLICATION app_handle, HCONTAINER *rsa_con_handle, HCONTAINER *sm2_con_handle)
{
    ULONG len = 0;
    char *buf = NULL;
    ULONG ret = SKF_EnumContainer(app_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumContainer 1 failed, err %08lX.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_EnumContainer 1 check passed!\n");
    buf = malloc(len);
    if(buf == NULL)
    {
        PRINT_RED("Alloc memory for container name failed.\n");
        return FALSE;
    }
    ret = SKF_EnumContainer(app_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumContainer 2 failed, err %08lX.\n", ret);
        free(buf);
        return FALSE;       
    }
    PRINT_GRN("SKF_EnumContainer 2 check passed!\n");
    if(isDumpInfo)
    {
        dump_null_seperator_buf("\tCON",buf,len);
    }

    BOOL isOpenPass = FALSE;
    BOOL isGetTypePass = FALSE;
    BOOL isFoundSM2Con = FALSE;
    BOOL isFoundRSACon = FALSE;
    BOOL isClosePass = FALSE;
    /*try open a SM2 container and a RSA container*/
    HCONTAINER cur_con_handle;
    ULONG cur_con_type = 0;
    char *con_names = buf;
    char *con_names_end = buf + len;
    while(con_names < con_names_end &&  *con_names != '\0')
    {
        ret = SKF_OpenContainer(app_handle, con_names, &cur_con_handle);
        if(ret != SAR_OK)
        {
            PRINT_RED("SKF_OpenContainer failed, err %08lX.\n", ret);
            free(buf);
            return FALSE;
        }
        isOpenPass = TRUE;
        ret = SKF_GetContainerType(cur_con_handle,&cur_con_type);
        if(ret != SAR_OK)
        {
            PRINT_RED("SKF_GetContainerType failed, err %08lX.\n", ret);
            free(buf);
            return FALSE;
        }
        isGetTypePass = TRUE;
        if(cur_con_type == 2 && isFoundSM2Con == FALSE)
        {
            /*got it*/
            isFoundSM2Con = TRUE;
            /*store container handler*/
            *sm2_con_handle = cur_con_handle;
        }
        else if(cur_con_type == 1 && isFoundRSACon == FALSE)
        {
            /*got it*/
            isFoundRSACon = TRUE;
            /*store container handler*/
            *rsa_con_handle = cur_con_handle;
        }
        else
        {
            ret = SKF_CloseContainer(cur_con_handle);
            if(ret != SAR_OK)
            {
                PRINT_RED("SKF_CloseContainer failed, err %08lX.\n", ret);
                free(buf);
                return FALSE;
            }
            isClosePass = TRUE;
        }
        if(isFoundSM2Con && isFoundRSACon)
        {
            /*we got both ras and sm2 container handler*/
            break;
        }
        /*goto current container name end.*/
        while(con_names < con_names_end && *con_names != '\0') ++con_names; 
        /*go to next container name begin.*/
        ++con_names;
    }

    free(buf);

    if(isOpenPass)
        PRINT_GRN("SKF_OpenContainer check passed!\n");

    if(isGetTypePass)
        PRINT_GRN("SKF_GetContainerType check passed!\n");

    if(isClosePass)
        PRINT_GRN("SKF_CloseContainer check passed!\n");

    PRINT_YLO("SKF_CreateContainer check skipped!\n");
    PRINT_YLO("SKF_DeleteContainer check skipped!\n");
    if(!isClosePass)
        PRINT_YLO("SKF_CloseContainer check skipped!\n");
    PRINT_YLO("SKF_ImportCertificate check skipped!\n");
    PRINT_YLO("SKF_ExportCertificate check skipped!\n");

    return TRUE;
}

ULONG try_generate_random(DEVHANDLE dev_handle)
{
    BYTE random_buf[32] = { 0 };
    ULONG random_len = sizeof(random_buf);
    ULONG ret = SKF_GenRandom(dev_handle, random_buf, random_len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GenRandom failed, err %08lX.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_GenRandom check passed!\n");
    if(isDumpInfo)
    {
        for(int i = 0; i < sizeof(random_buf); ++i)
        {
            if(i % 8 == 0) printf("\t");
            printf("%02X ",random_buf[i]);
            if(i % 8 == 7) printf("\n");
        }
    }
    return TRUE;
}

ULONG try_rsa_ext_key_check(DEVHANDLE dev_handle)
{
    /*SKF_GenExtRSAKey*/
    RSAPRIVATEKEYBLOB extRasPriKey;
    ULONG ret = SKF_GenExtRSAKey(dev_handle,1024,&extRasPriKey);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GenExtRSAKey failed, err %08lX.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_GenExtRSAKey check passed!\n");
    if(isDumpInfo)
    {
        dump_rsa_private_key("\tRASKEY",&extRasPriKey);
    }

    /*do extra key operation check*/
    ULONG rawDataLen = extRasPriKey.BitLen/8;
    ULONG encDataLen = 0;
    BYTE *rawData = (BYTE *)malloc(rawDataLen);
    if(rawData == NULL)
    {
        PRINT_RED("Alloc memory for raw data failed.");
        return FALSE;
    }
    for(unsigned int i = 0; i < rawDataLen; ++i)
    {
        rawData[i] = (BYTE)i;
    }
    ret = SKF_ExtRSAPubKeyOperation(dev_handle, (RSAPUBLICKEYBLOB *)&extRasPriKey, rawData, rawDataLen, NULL, &encDataLen);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_ExtRSAPubKeyOperation 1 failed, err %08lX.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_ExtRSAPubKeyOperation 1 check passed!\n");
    BYTE *encData = (BYTE *)malloc(encDataLen);
    if(encData == NULL)
    {
        PRINT_RED("Alloc memory for encrypt data failed.");
        return FALSE;
    }

    ret = SKF_ExtRSAPubKeyOperation(dev_handle, (RSAPUBLICKEYBLOB *)&extRasPriKey, rawData, rawDataLen, encData, &encDataLen);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_ExtRSAPubKeyOperation 2 failed, err %08lX.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_ExtRSAPubKeyOperation 2 check passed!\n");

    ULONG decDataLne = 0;
    ret = SKF_ExtRSAPriKeyOperation(dev_handle,&extRasPriKey,encData,encDataLen, NULL, &decDataLne);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_ExtRSAPriKeyOperation 1 failed, err %08lX.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_ExtRSAPriKeyOperation 1 check passed!\n");

    BYTE *decData = (BYTE *)malloc(decDataLne);
    if(decData == NULL)
    {
        PRINT_RED("Alloc memory for decrypt data failed.");
        return FALSE;
    }

    ret = SKF_ExtRSAPriKeyOperation(dev_handle,&extRasPriKey,encData,encDataLen, decData, &decDataLne);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_ExtRSAPriKeyOperation 2 failed, err %08lX.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_ExtRSAPriKeyOperation 2 check passed!\n");

    return TRUE;
}

ULONG try_rsa_check(DEVHANDLE dev_handle, HAPPLICATION app_handle, HCONTAINER rsa_con_handle)
{
    /*if has invalid rsa container handle, we can check rsa container*/
    if(rsa_con_handle)
    {
        int rawData[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
        ULONG rawDataLen = sizeof(rawData);
        ULONG signatureLen = 0;
        ULONG ret = SKF_RSASignData(rsa_con_handle,(BYTE *)rawData,rawDataLen,NULL,&signatureLen);
        if(ret != SAR_OK)
        {
            PRINT_RED("SKF_RSASignData 1 failed, err %08lX.\n", ret);
            return FALSE;
        }
        PRINT_GRN("SKF_RSASignData 1 check passed!\n");
        BYTE *signature = malloc(signatureLen);
        if(signature == NULL)
        {
            PRINT_RED("Alloc memory for signature failed.");
            return FALSE;
        }

        ret = SKF_RSASignData(rsa_con_handle,(BYTE *)rawData,rawDataLen,signature,&signatureLen);
        if(ret != SAR_OK)
        {
            PRINT_RED("SKF_RSASignData 2 failed, err %08lX.\n", ret);
            return FALSE;
        }
        PRINT_GRN("SKF_RSASignData 2 check passed!\n");

        RSAPUBLICKEYBLOB pubKey;
        ULONG pubKeyLen = sizeof(pubKey);
        ret = SKF_ExportPublicKey(rsa_con_handle,TRUE,(BYTE *)&pubKey,&pubKeyLen);
        if(ret != SAR_OK)
        {
            PRINT_RED("SKF_ExportPublicKey for rsa failed, err %08lX.\n", ret);
            return FALSE;
        }
        PRINT_GRN("SKF_ExportPublicKey for rsa check passed!\n");

        ret = SKF_RSAVerify(dev_handle,&pubKey,(BYTE *)rawData,rawDataLen,signature,signatureLen);
        if(ret != SAR_OK)
        {
            PRINT_RED("SKF_RSAVerify failed, err %08lX.\n", ret);
            return FALSE;
        }
        PRINT_GRN("SKF_RSAVerify check passed!\n");

        /*try to generate RAS key pair for test SKF_RSAExportSessionKey*/
        RSAPRIVATEKEYBLOB extRasPriKey;
        ret = SKF_GenExtRSAKey(dev_handle,1024,&extRasPriKey);
        if(ret == SAR_OK)
        {
            /*see GMT_0006*/
            ULONG SM4_ECB = 0x00000402;
            HANDLE sk_handle;
            BYTE enc_sk[1024] = {0};
            ULONG enc_sk_len = sizeof(enc_sk);
            ret = SKF_RSAExportSessionKey(rsa_con_handle,SM4_ECB,(RSAPUBLICKEYBLOB *)&extRasPriKey,enc_sk,&enc_sk_len,&sk_handle);
            if(ret != SAR_OK)
            {
                PRINT_RED("SKF_RSAExportSessionKey failed for SM4_ECB, err %08X.\n", (unsigned int)ret);
                printf("%u.\n",(unsigned int)enc_sk_len);
                return FALSE;
            }
            SKF_CloseHandle(sk_handle);
            PRINT_GRN("SKF_RSAExportSessionKey check passed!\n");
        }
        else
        {
            PRINT_YLO("SKF_RSAExportSessionKey check skipped!\n");
        }
    }
    else
    {
        PRINT_YLO("SKF_RSASignData check skipped!\n");
        PRINT_YLO("SKF_RSAVerify check skipped!\n");
        PRINT_YLO("SKF_ExportPublicKey for rsa check skipped!\n");
        PRINT_YLO("SKF_RSAExportSessionKey check skipped!\n");
    }
    PRINT_YLO("SKF_GenRSAKeyPair check skipped!\n");
    PRINT_YLO("SKF_ImportRSAKeyPair check skipped!\n");
    return TRUE;
}

ULONG try_crypto_service(DEVHANDLE dev_handle, HAPPLICATION app_handle, HCONTAINER rsa_con_handle, HCONTAINER sm2_con_handle)
{
    try_generate_random(dev_handle);
    printf("\n------------------------------------------\n");
    try_rsa_ext_key_check(dev_handle);
    printf("\n------------------------------------------\n");
    try_rsa_check(dev_handle,app_handle,rsa_con_handle);
    return TRUE;
}

int main(int argc, char *argv[])
{
    DEVHANDLE dev_handle;
    HAPPLICATION app_handle;
    HCONTAINER sm2_con_handle = NULL;
    HCONTAINER rsa_con_handle = NULL;
    ULONG check_ret = try_load_library();
    printf("\n------------------------------------------\n");
    if(check_ret == FALSE)
        return -1;
    
    check_ret = try_device_manager(&dev_handle);
    printf("\n------------------------------------------\n");

    if(check_ret == FALSE)
        return -1;
    
    check_ret = try_application_manger(dev_handle,&app_handle);
    printf("\n------------------------------------------\n");
    
    if(check_ret == FALSE)
        return -1;
    
    /*even failed, we also can do next check*/
    check_ret = try_file_manager(app_handle);
    printf("\n------------------------------------------\n");

    check_ret = try_access_control(dev_handle,app_handle);
    printf("\n------------------------------------------\n");

    if(check_ret == FALSE)
        return -1;

    check_ret = try_container_manager(dev_handle,app_handle,&rsa_con_handle,&sm2_con_handle);
    printf("\n------------------------------------------\n");

    try_crypto_service(dev_handle, app_handle, rsa_con_handle, sm2_con_handle);

    return 0;
}