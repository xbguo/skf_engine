#include "skf.h"
#include "skf_ext.h"
#include "skf_int.h"

#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>

#undef SKF_FUNC_TABLE_ENTRY
#define SKF_FUNC_TABLE_ENTRY(X) {#X, X##_ID}
static struct SKF_FUNC_NAME_ID skf_func_list[] = 
{
    SKF_FUNC_TABLE_ENTRYS,
    {NULL, SKF_FUNCTION_MAX_ID}
};

static SKF_LOG_FUNC_PTR skf_engine_log_func = NULL;
static struct SKF_FUNC_TABLE skf_func_table;


void skf_engine_log(const char *fmt, ...)
{
    char logbuf[2048] = {0};
    va_list ap;
    va_start(ap,fmt);
    vsnprintf(logbuf,sizeof(logbuf)-1,fmt,ap);
    va_end(ap);
    if(skf_engine_log_func)
    {
        skf_engine_log_func(logbuf);
    }
    else
    {
        fprintf(stderr,"%s\n",logbuf);
    }
    return;
}

void DEVAPI SKF_SetLogFunction(SKF_LOG_FUNC_PTR logFunc)
{
    skf_engine_log_func = logFunc;
    return;
}

ULONG DEVAPI SKF_LoadLibrary(const char *path)
{
    memset(&skf_func_table,0,sizeof(skf_func_table));
    lib_handle_t handle = load_skf_library(path);
    if(!handle)
    {
        return SAR_FAIL;
    }

    skf_func_table.skf_lib_handle = handle;
    int index = 0;
    while(skf_func_list[index].func_name)
    {
        const char *name = skf_func_list[index].func_name;
        const int id = skf_func_list[index].func_id;
        skf_func_table.skf_func_addr[id] = get_skf_func_addr(handle,name);
        ++index;
    }
    return SAR_OK;
}

ULONG DEVAPI SKF_UnloadLibrary()
{
    if(skf_func_table.skf_lib_handle)
    {
        unload_skf_library(skf_func_table.skf_lib_handle);
        skf_func_table.skf_lib_handle = NULL;
    }
    memset(skf_func_table.skf_func_addr,0,sizeof(skf_func_table.skf_func_addr));
    return SAR_OK;
}


#define GET_SKF_FUNC_ADDR_FROM_TABLE(F,V) if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR;\
                                            F##_PTR V = (F##_PTR)skf_func_table.skf_func_addr[F##_ID];\
                                            if(!V) return SAR_NOTSUPPORTYETERR

/*7.1 device mananger*/

/*GMT_0016 7.1.2*/
ULONG DEVAPI SKF_WaitForDevEvent
(
    LPSTR szDevName,
    ULONG pulDevNameLen,
    ULONG pulEvent
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_WaitForDevEvent,func);
    return func(szDevName,pulDevNameLen,pulEvent);
}

/*GMT_0016 7.1.3*/
ULONG DEVAPI SKF_CancelWaitForDevEvent()
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_CancelWaitForDevEvent,func);
    return func();
}

/*GMT_0016 7.1.4*/
ULONG DEVAPI SKF_EnumDev
(
    BOOL bPresent,
    LPSTR szNameList,
    ULONG *pulSize
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_EnumDev,func);
    return func(bPresent,szNameList,pulSize);
}

/*GMT_0016 7.1.5*/
ULONG DEVAPI SKF_ConnectDev
(
    LPSTR szName,
    DEVHANDLE *phDev
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ConnectDev,func);
    return func(szName,phDev);
}


/*GMT_0016 7.1.6*/
ULONG DEVAPI SKF_DisConnectDev
(
    DEVHANDLE hDev
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DisConnectDev,func);
    return func(hDev);
}

/*GMT_0016 7.1.7*/
ULONG DEVAPI SKF_GetDevState
(
    LPSTR szDevName,
    ULONG *pulDevState
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GetDevState,func);
    return func(szDevName,pulDevState);
}

/*GMT_0016 7.1.8*/
ULONG DEVAPI SKF_SetLabel
(
    DEVHANDLE hDev,
    LPSTR szLabel
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_SetLabel,func);
    return func(hDev,szLabel);
}

/*GMT_0016 7.1.9*/
ULONG DEVAPI SKF_GetDevInfo
(
    DEVHANDLE hDev,
    DEVINFO * pDevInfo
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GetDevInfo,func);
    return func(hDev,pDevInfo);
}

/*GMT_0016 7.1.10*/
ULONG DEVAPI SKF_LockDev
(
    DEVHANDLE hDev,
    ULONG ulTimeOut
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_LockDev,func);
    return func(hDev,ulTimeOut);
}

/*GMT_0016 7.1.11*/
ULONG DEVAPI SKF_UnlockDev
(
    DEVHANDLE hDev
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_UnlockDev,func);
    return func(hDev);
}


/*GMT_0016 7.1.12*/
ULONG DEVAPI SKF_Transmit
(
    DEVHANDLE hDev,
    BYTE *pbCommand,
    ULONG ulCommandLen,
    BYTE *pbData,
    ULONG *pulDataLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_Transmit,func);
    return func(hDev, pbCommand,ulCommandLen,pbData,pulDataLen);
}

/*7.2 access control*/

/*GMT_0016 7.2.2*/
ULONG DEVAPI SKF_ChangeDevAuthKey
(
    DEVHANDLE hDev,
    BYTE *pbKeyValue,
    ULONG ulKeyLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ChangeDevAuthKey,func);
    return func(hDev,pbKeyValue,ulKeyLen);
}

/*GMT_0016 7.2.3*/
ULONG DEVAPI SKF_DevAuth
(
    DEVHANDLE hDev,
    BYTE *pbAuthData,
    ULONG ulLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DevAuth,func);
    return func(hDev,pbAuthData,ulLen);
}

/*GMT_0016 7.2.4*/
ULONG DEVAPI SKF_ChangePIN
(
    HAPPLICATION hApplication,
    ULONG ulPINType,
    LPSTR szOldPin,
    LPSTR szNewPin,
    ULONG *pulRetryCount
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ChangePIN,func);
    return func(hApplication,ulPINType,szOldPin,szNewPin,pulRetryCount);
}


/*GMT_0016 7.2.5*/
ULONG DEVAPI SKF_GetPINInfo
(
    HAPPLICATION hApplication,
    ULONG ulPINType,
    ULONG *pulMaxRetryCount,
    ULONG *pulRemainRetryCount,
    BOOL *pbDefaultPin
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GetPINInfo,func);
    return func(hApplication,ulPINType,pulMaxRetryCount,pulRemainRetryCount,pbDefaultPin);
}

/*GMT_0016 7.2.6*/
ULONG DEVAPI SKF_VerifyPIN
(
    HAPPLICATION hApplication,
    ULONG ulPINType,
    LPSTR szPIN,
    ULONG *pulRetryCount
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_VerifyPIN,func);
    return func(hApplication,ulPINType,szPIN,pulRetryCount);
}

/*GMT_0016 7.2.7*/
ULONG DEVAPI SKF_UnblockPIN
(
    HAPPLICATION hApplication,
    LPSTR szAdminPIN,
    LPSTR szNewUserPIN,
    ULONG *pulRetryCount
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_UnblockPIN,func);
    return func(hApplication,szAdminPIN,szNewUserPIN,pulRetryCount);
}

/*GMT_0016 7.2.8*/
ULONG DEVAPI SKF_ClearSecureState
(
    HAPPLICATION hApplication
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ClearSecureState,func);
    return func(hApplication);
}

/*7.3 Application manager*/

/*GMT_0016 7.3.2*/
ULONG DEVAPI SKF_CreateApplication
(
    DEVHANDLE hDev,
    LPSTR szAppName,
    LPSTR szAdminPin,
    DWORD dwAdminPinRetryCount,
    LPSTR szUserPin,
    DWORD dwUserPinRetryCount,
    DWORD dwCreateFileRigths,
    HAPPLICATION *phApplication
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_CreateApplication,func);
    return func(hDev,szAppName,szAdminPin,dwAdminPinRetryCount,szUserPin,dwUserPinRetryCount,dwCreateFileRigths,phApplication);
}

/*GMT_0016 7.3.3*/
ULONG DEVAPI SKF_EnumApplication
(
    DEVHANDLE hDev,
    LPSTR szAppName,
    ULONG *pulSize
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_EnumApplication,func);
    return func(hDev,szAppName,pulSize);
}

/*GMT_0016 7.3.4*/
ULONG DEVAPI SKF_DeleteApplication
(
    DEVHANDLE hDev,
    LPSTR szAppName
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DeleteApplication,func);
    return func(hDev,szAppName);
}

/*GMT_0016 7.3.5*/
ULONG DEVAPI SKF_OpenApplication
(
    DEVHANDLE hDev,
    LPSTR szAppName,
    HAPPLICATION *phApplication
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_OpenApplication,func);
    return func(hDev,szAppName,phApplication);
}

/*GMT_0016 7.3.6*/
ULONG DEVAPI SKF_CloseApplication
(
    HAPPLICATION hApplication
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_CloseApplication,func);
    return func(hApplication);
}

/*7.4 file manager*/

/*GMT_0016 7.4.2*/
ULONG DEVAPI SKF_CreateFile
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    ULONG ulFileSize,
    ULONG ulReadRights,
    ULONG ulWriteRights
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_CreateFile,func);
    return func(hApplication,szFileName,ulFileSize,ulReadRights,ulWriteRights);
}


/*GMT_0016 7.4.3*/
ULONG DEVAPI SKF_DeleteFile
(
    HAPPLICATION hApplication,
    LPSTR szFileName
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DeleteFile,func);
    return func(hApplication,szFileName);
}

/*GMT_0016 7.4.4*/
ULONG DEVAPI SKF_EnumFiles
(
    HAPPLICATION hApplication,
    LPSTR szFileList,
    ULONG *pulSize
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_EnumFiles,func);
    return func(hApplication,szFileList,pulSize);
}

/*GMT_0016 7.4.5*/
ULONG DEVAPI SKF_GetFileInfo
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    FILEATTRIBUTE *pFileInfo
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GetFileInfo,func);
    return func(hApplication,szFileName,pFileInfo);
}

/*GMT_0016 7.4.6*/
ULONG DEVAPI SKF_ReadFile
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    ULONG ulOffset,
    ULONG ulSize,
    BYTE *pbOutData,
    ULONG *pulOutLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ReadFile,func);
    return func(hApplication,szFileName,ulOffset,ulSize,pbOutData,pulOutLen);
}

/*GMT_0016 7.4.7*/
ULONG DEVAPI SKF_WriteFile
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    LONG ulOffset,
    BYTE *pbData,
    ULONG ulSize
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_WriteFile,func);
    return func(hApplication,szFileName,ulOffset,pbData,ulSize);
}

/*7.5 Container manager*/

/*GMT_0016 7.5.2*/
ULONG DEVAPI SKF_CreateContainer
(
    HAPPLICATION hApplication,
    LPSTR szContainerName,
    HCONTAINER *phContainer
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_CreateContainer,func);
    return func(hApplication,szContainerName,phContainer);
}

/*GMT_0016 7.5.3*/
ULONG DEVAPI SKF_DeleteContainer
(
    HAPPLICATION hApplication,
    LPSTR szContainerName
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DeleteContainer,func);
    return func(hApplication,szContainerName);
}

/*GMT_0016 7.5.4*/
ULONG DEVAPI SKF_OpenContainer
(
    HAPPLICATION hApplication,
    LPSTR szContainerName,
    HCONTAINER *phContainer
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_OpenContainer,func);
    return func(hApplication,szContainerName,phContainer);
}

/*GMT_0016 7.5.5*/
ULONG DEVAPI SKF_CloseContainer
(
    HCONTAINER hContainer
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_CloseContainer,func);
    return func(hContainer);
}

/*GMT_0016 7.5.6 missing?*/
ULONG DEVAPI SKF_EnumContainer
(
    HAPPLICATION hApplication,
    LPSTR szContainerName,
    ULONG *pulSize
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_EnumContainer,func);
    return func(hApplication,szContainerName,pulSize);
}

/*GMT_0016 7.5.7*/
ULONG DEVAPI SKF_GetContainerType
(
    HCONTAINER hContainer,
    ULONG *pulContainerType
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GetContainerType,func);
    return func(hContainer,pulContainerType);
}

/*GMT_0016 7.5.8*/
ULONG DEVAPI SKF_ImportCertificate
(
    HCONTAINER hContainter,
    BOOL bSignFlag,
    BYTE *pbCert,
    ULONG ulCertLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ImportCertificate,func);
    return func(hContainter,bSignFlag,pbCert,ulCertLen);
}

/*GMT_0016 7.5.9*/
ULONG DEVAPI SKF_ExportCertificate
(
    HCONTAINER hContainer,
    BOOL bSignFlag,
    BYTE *pbCert,
    ULONG *pulCertLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ExportCertificate,func);
    return func(hContainer,bSignFlag,pbCert,pulCertLen);
}

/*crypto service*/

/*GMT_0016 7.6.2*/
ULONG DEVAPI SKF_GenRandom
(
    DEVHANDLE hDev,
    BYTE *pbRandom,
    ULONG ulRandomLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GenRandom,func);
    return func(hDev,pbRandom,ulRandomLen);
}

/*GMT_0016 7.6.3*/
ULONG DEVAPI SKF_GenExtRSAKey
(
    DEVHANDLE hDev,
    ULONG ulBitsLen,
    RSAPRIVATEKEYBLOB *pBlob
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GenExtRSAKey,func);
    return func(hDev,ulBitsLen,pBlob);
}

/*GMT_0016 7.6.4*/
ULONG DEVAPI SKF_GenRSAKeyPair
(
    HCONTAINER hContainer,
    ULONG ulBitsLen,
    RSAPUBLICKEYBLOB *pBlob
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GenRSAKeyPair,func);
    return func(hContainer,ulBitsLen,pBlob);
}

/*GMT_0016 7.6.5*/
ULONG DEVAPI SKF_ImportRSAKeyPair
(
    HCONTAINER hContainer,
    ULONG ulSymAlgId,
    BYTE *pbWrappedKey,
    ULONG ulWrappedKeyLen,
    BYTE *pbEncryptedData,
    ULONG ulEncryptedDataLen   
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ImportRSAKeyPair,func);
    return func(hContainer,ulSymAlgId,pbWrappedKey,ulWrappedKeyLen,pbEncryptedData,ulEncryptedDataLen);
}

/*GMT_0016 7.6.6*/
ULONG DEVAPI SKF_RSASignData
(
    HCONTAINER hContainer,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbSignature,
    ULONG *pulSignLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_RSASignData,func);
    return func(hContainer,pbData,ulDataLen,pbSignature,pulSignLen);
}

/*GMT_0016 7.6.7*/
ULONG DEVAPI SKF_RSAVerify
(
    DEVHANDLE hDev,
    RSAPUBLICKEYBLOB *pRSAPubKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbSignature,
    ULONG ulSignLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_RSAVerify,func);
    return func(hDev,pRSAPubKeyBlob,pbData,ulDataLen,pbSignature,ulSignLen);
}


/*GMT_0016 7.6.8*/
ULONG DEVAPI SKF_RSAExportSessionKey
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    RSAPUBLICKEYBLOB *pPubKey,
    BYTE *pbData,
    ULONG *pulDataLen,
    HANDLE *phSessionKey
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_RSAExportSessionKey,func);
    return func(hContainer,ulAlgId,pPubKey,pbData,pulDataLen,phSessionKey);
}

/*GMT_0016 7.6.9*/
ULONG DEVAPI SKF_ExtRSAPubKeyOperation
(
    DEVHANDLE hDev,
    RSAPUBLICKEYBLOB *pRSAPubKeyBlob,
    BYTE *pbInput,
    ULONG ulInputLen,
    BYTE *pbOutput,
    ULONG *pulOutputLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ExtRSAPubKeyOperation,func);
    return func(hDev,pRSAPubKeyBlob,pbInput,ulInputLen,pbOutput,pulOutputLen);
}

/*GMT_0016 7.6.10*/
ULONG DEVAPI SKF_ExtRSAPriKeyOperation
(
    DEVHANDLE hDev,
    RSAPRIVATEKEYBLOB *pRSAPriKeyBlob,
    BYTE *pbInput,
    ULONG ulInputLen,
    BYTE *pbOutput,
    ULONG *pulOutputLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ExtRSAPriKeyOperation,func);
    return func(hDev,pRSAPriKeyBlob,pbInput,ulInputLen,pbOutput,pulOutputLen);
}

/*GMT_0016 7.6.11*/
ULONG DEVAPI SKF_GenECCKeyPair
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    ECCPUBLICKEYBLOB *pBlob
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GenECCKeyPair,func);
    return func(hContainer,ulAlgId,pBlob);
}

/*GMT_0016 7.6.12*/
ULONG DEVAPI SKF_ImportECCKeyPair
(
    HCONTAINER hContainer,
    ENVELOPEDKEYBLOB *pEnvelopedKeyBlob
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ImportECCKeyPair,func);
    return func(hContainer,pEnvelopedKeyBlob);
}

/*GMT_0016 7.6.13*/
ULONG DEVAPI SKF_ECCSignData
(
    HCONTAINER hContainer,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pSignature
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ECCSignData,func);
    return func(hContainer,pbData,ulDataLen,pSignature);
}

/*GMT_0016 7.6.14*/
ULONG DEVAPI SKF_ECCVerify
(
    DEVHANDLE hDev,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pSignature
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ECCVerify,func);
    return func(hDev,pECCPubKeyBlob,pbData,ulDataLen,pSignature);
}

/*GMT_0016 7.6.15*/
ULONG DEVAPI SKF_ECCExportSessionKey
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    ECCPUBLICKEYBLOB *pPubKey,
    ECCCIPHERBLOB *pData,
    HANDLE *phSessionKey
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ECCExportSessionKey,func);
    return func(hContainer,ulAlgId,pPubKey,pData,phSessionKey);
}

/*GMT_0016 7.6.16*/
ULONG DEVAPI SKF_ExtECCEncrypt
(
    DEVHANDLE hDev,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    BYTE *pbPlainText,
    ULONG ulPlainTextLen,
    ECCCIPHERBLOB *pCipherText
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ExtECCEncrypt,func);
    return func(hDev,pECCPubKeyBlob,pbPlainText,ulPlainTextLen,pCipherText);
}


/*GMT_0016 7.6.17*/
ULONG DEVAPI SKF_ExtECCDecrypt
(
    DEVHANDLE hDev,
    ECCPRIVATEKEYBLOB *pECCPriKeyBlob,
    ECCCIPHERBLOB *pCipherText,
    BYTE *pbPlainText,
    ULONG *ulPlainTextLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ExtECCDecrypt,func);
    return func(hDev,pECCPriKeyBlob,pCipherText,pbPlainText,ulPlainTextLen);
}

/*GMT_0016 7.6.18*/
ULONG DEVAPI SKF_ExtECCSign
(
    DEVHANDLE hDev,
    ECCPRIVATEKEYBLOB *pECCPriKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pbSignature
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ExtECCSign,func);
    return func(hDev,pECCPriKeyBlob,pbData,ulDataLen,pbSignature);
}

/*GMT_0016 7.6.19*/
ULONG DEVAPI SKF_ExtECCVerify
(
    DEVHANDLE hDev,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pSignature
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ExtECCVerify,func);
    return func(hDev,pECCPubKeyBlob,pbData,ulDataLen,pSignature);
}

/*GMT_0016 7.6.20*/
ULONG DEVAPI SKF_GenerateAgreementDataWithECC
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    ECCPUBLICKEYBLOB *PTempECCPubKeyBlob,
    BYTE *pbID,
    ULONG ulIDLen,
    HANDLE *phAgreementHandle
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GenerateAgreementDataWithECC,func);
    return func(hContainer,ulAlgId,PTempECCPubKeyBlob,pbID,ulIDLen,phAgreementHandle);
}

/*GMT_0016 7.6.21*/
ULONG DEVAPI SKF_GenerateAgreementDataAndKeyWithECC
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    ECCPUBLICKEYBLOB *pSponsorECCPubKeyBlob,
    ECCPUBLICKEYBLOB *pSponsorTempECCPubKeyBlob,
    ECCPUBLICKEYBLOB *pTempECCPubKeyBlob,
    BYTE *pbID,
    ULONG ulIDLen,
    BYTE *pbSponsorID,
    ULONG ulSponsorIDLen,
    HANDLE *phKeyHandle
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GenerateAgreementDataAndKeyWithECC,func);
    return func(hContainer,ulAlgId,pSponsorECCPubKeyBlob,pSponsorTempECCPubKeyBlob,pTempECCPubKeyBlob,
        pbID,ulIDLen,pbSponsorID,ulSponsorIDLen,phKeyHandle);
}


/*GMT_0016 7.6.22*/
ULONG DEVAPI SKF_GenerateKeyWithECC
(
    HANDLE hAgreementHandle,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    ECCPUBLICKEYBLOB *pTemECCPubKeyBlob,
    BYTE *pbID,
    ULONG ulIDLen,
    HANDLE *phKeyHandle
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_GenerateKeyWithECC,func);
    return func(hAgreementHandle,pECCPubKeyBlob,pTemECCPubKeyBlob,pbID,ulIDLen,phKeyHandle);
}


/*GMT_0016 7.6.23*/
ULONG DEVAPI SKF_ExportPublicKey
(
    HCONTAINER hContainer,
    BOOL bSignFlag,
    BYTE *pbBlob,
    ULONG *pulBlobLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ExportPublicKey,func);
    return func(hContainer,bSignFlag,pbBlob,pulBlobLen);
}

/*GMT_0016 7.6.24*/
ULONG DEVAPI SKF_ImportSessionKey
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    BYTE *pbWrapedData,
    ULONG ulWrapedLen,
    HANDLE *phKey
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ImportSessionKey,func);
    return func(hContainer,ulAlgId,pbWrapedData,ulWrapedLen,phKey);
}


/*GMT_0016 7.6.25*/
ULONG DEVAPI SKF_SetSymmKey
(
    DEVHANDLE hDev,
    BYTE *pbKey,
    ULONG ulAlgID,
    HANDLE *phKey
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_SetSymmKey,func);
    return func(hDev,pbKey,ulAlgID,phKey);
}

/*GMT_0016 7.6.26*/
ULONG DEVAPI SKF_EncryptInit
(
    HANDLE hKey,
    BLOCKCIPHERPARAM EncryptParam
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_EncryptInit,func);
    return func(hKey,EncryptParam);
}


/*GMT_0016 7.6.27*/
ULONG DEVAPI SKF_Encrypt
(
    HANDLE hKey,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbEncryptedData,
    ULONG *pulEncryptedLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_Encrypt,func);
    return func(hKey,pbData,ulDataLen,pbEncryptedData,pulEncryptedLen);
}


/*GMT_0016 7.6.28*/
ULONG DEVAPI SKF_EncryptUpdate
(
    HANDLE hKey,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbEncryptedData,
    ULONG *pulEncryptedLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_EncryptUpdate,func);
    return func(hKey,pbData,ulDataLen,pbEncryptedData,pulEncryptedLen);
}

/*GMT_0016 7.6.29*/
ULONG DEVAPI SKF_EncryptFinal
(
    HANDLE hKey,
    BYTE *pbEncryptedData,
    ULONG *pulEncryptedLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_EncryptFinal,func);
    return func(hKey,pbEncryptedData,pulEncryptedLen);
}

/*GMT_0016 7.6.30*/
ULONG DEVAPI SKF_DecryptInit
(
    HANDLE hKey,
    BLOCKCIPHERPARAM DecryptParam
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DecryptInit,func);
    return func(hKey,DecryptParam);
}

/*GMT_0016 7.6.31*/
ULONG DEVAPI SKF_Decrypt
(
    HANDLE hKey,
    BYTE *pbEncryptedData,
    ULONG ulEncryptedLen,
    BYTE *pbData,
    ULONG ulDataLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_Decrypt,func);
    return func(hKey,pbEncryptedData,ulEncryptedLen,pbData,ulDataLen);
}


/*GMT_0016 7.6.32*/
ULONG DEVAPI SKF_DecryptUpdate
(
    HANDLE hKey,
    BYTE *pbEncryptedData,
    ULONG ulEncryptedLen,
    BYTE *pbData,
    ULONG *pulDataLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DecryptUpdate,func);
    return func(hKey,pbEncryptedData,ulEncryptedLen,pbData,pulDataLen);
}

/*GMT_0016 7.6.33*/
ULONG DEVAPI SKF_DecryptFinal
(
    HANDLE hKey,
    BYTE *pbDecryptedData,
    ULONG *pulDecryptedLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DecryptFinal,func);
    return func(hKey,pbDecryptedData,pulDecryptedLen);
}

/*GMT_0016 7.6.34*/
ULONG DEVAPI SKF_DigestInit
(
    DEVHANDLE hDev,
    ULONG ulAlgID,
    ECCPUBLICKEYBLOB *pPubKey,
    unsigned char *pucID,
    ULONG ulIDLen,
    HANDLE *phHash
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DigestInit,func);
    return func(hDev,ulAlgID,pPubKey,pucID,ulIDLen,phHash);
}

/*GMT_0016 7.6.35*/
ULONG DEVAPI SKF_Digest
(
    HANDLE hHash,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbHashData,
    ULONG *pulHashLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_Digest,func);
    return func(hHash,pbData,ulDataLen,pbHashData,pulHashLen);
}

/*GMT_0016 7.6.36*/
ULONG DEVAPI SKF_DigestUpdate
(
    HANDLE hHash,
    BYTE *pbData,
    ULONG ulDataLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DigestUpdate,func);
    return func(hHash,pbData,ulDataLen);
}

/*GMT_0016 7.6.37*/
ULONG DEVAPI SKF_DigestFinal
(
    HANDLE hHash,
    BYTE *pbHashData,
    ULONG *pulHashLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DigestFinal,func);
    return func(hHash,pbHashData,pulHashLen);
}


/*GMT_0016 7.6.38*/
ULONG DEVAPI SKF_MacInit
(
    HANDLE hKey,
    BLOCKCIPHERPARAM *pMacParam,
    HANDLE *phMac
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_MacInit,func);
    return func(hKey,pMacParam,phMac);
}

/*GMT_0016 7.6.39*/
ULONG DEVAPI SKF_Mac
(
    HANDLE hMac,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbMacData,
    ULONG *pulMacLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_Mac,func);
    return func(hMac,pbData,ulDataLen,pbMacData,pulMacLen);
}

/*GMT_0016 7.6.40*/
ULONG DEVAPI SKF_MacUpdate
(
    HANDLE hMac,
    BYTE *pbData,
    ULONG ulDataLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_MacUpdate,func);
    return func(hMac,pbData,ulDataLen);
}

/*GMT_0016 7.6.41*/
ULONG DEVAPI SKF_MacFinal
(
    HANDLE hMac,
    BYTE *pbMacData,
    ULONG *pulMacDataLen
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_MacFinal,func);
    return func(hMac,pbMacData,pulMacDataLen);
}

/*GMT_0016 7.6.42*/
ULONG DEVAPI SKF_CloseHandle
(
    HANDLE hHandle
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_CloseHandle,func);
    return func(hHandle);
}
