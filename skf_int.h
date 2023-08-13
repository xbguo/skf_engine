#ifndef __SKF_INT_H__
#define __SKF_INT_H__

#include "skf.h"
#include "skf_loader.h"

#define SKF_FUNC_TABLE_ENTRY(X) X##_ID
#define SKF_FUNC_TABLE_ENTRYS \
        SKF_FUNC_TABLE_ENTRY(SKF_WaitForDevEvent),\
        SKF_FUNC_TABLE_ENTRY(SKF_CancelWaitForDevEvent),\
        SKF_FUNC_TABLE_ENTRY(SKF_EnumDev),\
        SKF_FUNC_TABLE_ENTRY(SKF_ConnectDev),\
        SKF_FUNC_TABLE_ENTRY(SKF_DisConnectDev),\
        SKF_FUNC_TABLE_ENTRY(SKF_GetDevState),\
        SKF_FUNC_TABLE_ENTRY(SKF_SetLabel),\
        SKF_FUNC_TABLE_ENTRY(SKF_GetDevInfo),\
        SKF_FUNC_TABLE_ENTRY(SKF_LockDev),\
        SKF_FUNC_TABLE_ENTRY(SKF_UnlockDev),\
        SKF_FUNC_TABLE_ENTRY(SKF_Transmit),\
        SKF_FUNC_TABLE_ENTRY(SKF_ChangeDevAuthKey),\
        SKF_FUNC_TABLE_ENTRY(SKF_DevAuth),\
        SKF_FUNC_TABLE_ENTRY(SKF_ChangePIN),\
        SKF_FUNC_TABLE_ENTRY(SKF_GetPINInfo),\
        SKF_FUNC_TABLE_ENTRY(SKF_VerifyPIN),\
        SKF_FUNC_TABLE_ENTRY(SKF_UnblockPIN),\
        SKF_FUNC_TABLE_ENTRY(SKF_ClearSecureState),\
        SKF_FUNC_TABLE_ENTRY(SKF_CreateApplication),\
        SKF_FUNC_TABLE_ENTRY(SKF_EnumApplication),\
        SKF_FUNC_TABLE_ENTRY(SKF_DeleteApplication),\
        SKF_FUNC_TABLE_ENTRY(SKF_OpenApplication),\
        SKF_FUNC_TABLE_ENTRY(SKF_CloseApplication),\
        SKF_FUNC_TABLE_ENTRY(SKF_CreateFile),\
        SKF_FUNC_TABLE_ENTRY(SKF_DeleteFile),\
        SKF_FUNC_TABLE_ENTRY(SKF_EnumFiles),\
        SKF_FUNC_TABLE_ENTRY(SKF_GetFileInfo),\
        SKF_FUNC_TABLE_ENTRY(SKF_ReadFile),\
        SKF_FUNC_TABLE_ENTRY(SKF_WriteFile),\
        SKF_FUNC_TABLE_ENTRY(SKF_CreateContainer),\
        SKF_FUNC_TABLE_ENTRY(SKF_DeleteContainter),\
        SKF_FUNC_TABLE_ENTRY(SKF_OpenContainer),\
        SKF_FUNC_TABLE_ENTRY(SKF_CloseContainer),\
        SKF_FUNC_TABLE_ENTRY(SKF_EnumContainer),\
        SKF_FUNC_TABLE_ENTRY(SKF_GetContainerType),\
        SKF_FUNC_TABLE_ENTRY(SKF_ImportCertificate),\
        SKF_FUNC_TABLE_ENTRY(SKF_ExportCertificate),\
        SKF_FUNC_TABLE_ENTRY(SKF_GenRandom),\
        SKF_FUNC_TABLE_ENTRY(SKF_GenExtRSAKey),\
        SKF_FUNC_TABLE_ENTRY(SKF_GenRSAKeyPair),\
        SKF_FUNC_TABLE_ENTRY(SKF_ImportRSAKeyPair),\
        SKF_FUNC_TABLE_ENTRY(SKF_RSASignData),\
        SKF_FUNC_TABLE_ENTRY(SKF_RSAVerify),\
        SKF_FUNC_TABLE_ENTRY(SKF_RSAExportSessionKey),\
        SKF_FUNC_TABLE_ENTRY(SKF_ExtRSAPubKeyOperation),\
        SKF_FUNC_TABLE_ENTRY(SKF_ExtRSAPriKeyOperation),\
        SKF_FUNC_TABLE_ENTRY(SKF_GenECCKeyPair),\
        SKF_FUNC_TABLE_ENTRY(SKF_ImportECCKeyPair),\
        SKF_FUNC_TABLE_ENTRY(SKF_ECCSignData),\
        SKF_FUNC_TABLE_ENTRY(SKF_ECCVerify),\
        SKF_FUNC_TABLE_ENTRY(SKF_ECCExportSessionKey),\
        SKF_FUNC_TABLE_ENTRY(SKF_ExtECCEncrypt),\
        SKF_FUNC_TABLE_ENTRY(SKF_ExtECCDecrypt),\
        SKF_FUNC_TABLE_ENTRY(SKF_ExtECCSign),\
        SKF_FUNC_TABLE_ENTRY(SKF_ExtECCVerify),\
        SKF_FUNC_TABLE_ENTRY(SKF_GenerateAgreementDataWithECC),\
        SKF_FUNC_TABLE_ENTRY(SKF_GenerateAgreementDataAndKeyWithECC),\
        SKF_FUNC_TABLE_ENTRY(SKF_GenerateKeyWithECC),\
        SKF_FUNC_TABLE_ENTRY(SKF_ExportPublicKey),\
        SKF_FUNC_TABLE_ENTRY(SKF_ImportSessionKey),\
        SKF_FUNC_TABLE_ENTRY(SKF_SetSymmKey),\
        SKF_FUNC_TABLE_ENTRY(SKF_EncryptInit),\
        SKF_FUNC_TABLE_ENTRY(SKF_Encrypt),\
        SKF_FUNC_TABLE_ENTRY(SKF_EncryptUpdate),\
        SKF_FUNC_TABLE_ENTRY(SKF_EncryptFinal),\
        SKF_FUNC_TABLE_ENTRY(SKF_DecryptInit),\
        SKF_FUNC_TABLE_ENTRY(SKF_Decrypt),\
        SKF_FUNC_TABLE_ENTRY(SKF_DecryptUpdate),\
        SKF_FUNC_TABLE_ENTRY(SKF_DecryptFinal),\
        SKF_FUNC_TABLE_ENTRY(SKF_DigestInit),\
        SKF_FUNC_TABLE_ENTRY(SKF_Digest),\
        SKF_FUNC_TABLE_ENTRY(SKF_DigestUpdate),\
        SKF_FUNC_TABLE_ENTRY(SKF_DigestFinal),\
        SKF_FUNC_TABLE_ENTRY(SKF_MacInit),\
        SKF_FUNC_TABLE_ENTRY(SKF_Mac),\
        SKF_FUNC_TABLE_ENTRY(SKF_MacUpdate),\
        SKF_FUNC_TABLE_ENTRY(SKF_MacFinal),\
        SKF_FUNC_TABLE_ENTRY(SKF_CloseHandle)

enum SKF_FUNC_ID
{
    SKF_FUNC_TABLE_ENTRYS,
    SKF_FUNCTION_MAX_ID
};

struct SKF_FUNC_NAME_ID
{
    const char * const func_name;
    const int func_id;
};

struct SKF_FUNC_TABLE
{
    lib_handle_t skf_lib_handle;
    void *skf_func_addr[SKF_FUNCTION_MAX_ID];
};

void skf_engine_log(const char *fmt, ...);
typedef int(*SKF_LOG_FUNC_PTR)(const char *log);



/*7.1 device mananger*/

/*GMT_0016 7.1.2*/
typedef ULONG (DEVAPI *SKF_WaitForDevEvent_PTR)
(
    LPSTR szDevName,
    ULONG pulDevNameLen,
    ULONG pulEvent
);

/*GMT_0016 7.1.3*/
typedef ULONG (DEVAPI *SKF_CancelWaitForDevEvent_PTR)();

/*GMT_0016 7.1.4*/
typedef ULONG (DEVAPI *SKF_EnumDev_PTR)
(
    BOOL bPresent,
    LPSTR szNameList,
    ULONG *pulSize
);

/*GMT_0016 7.1.5*/
typedef ULONG (DEVAPI *SKF_ConnectDev_PTR)
(
    LPSTR szName,
    DEVHANDLE *phDev
);

/*GMT_0016 7.1.6*/
typedef ULONG (DEVAPI *SKF_DisConnectDev_PTR)
(
    DEVHANDLE hDev
);


/*GMT_0016 7.1.7*/
typedef ULONG (DEVAPI *SKF_GetDevState_PTR)
(
    LPSTR szDevName,
    ULONG *pulDevState
);

/*GMT_0016 7.1.8*/
typedef ULONG (DEVAPI *SKF_SetLabel_PTR)
(
    DEVHANDLE hDev,
    LPSTR szLabel
);


/*GMT_0016 7.1.9*/
typedef ULONG (DEVAPI *SKF_GetDevInfo_PTR)
(
    DEVHANDLE hDev,
    DEVINFO * pDevInfo
);

/*GMT_0016 7.1.10*/
typedef ULONG (DEVAPI *SKF_LockDev_PTR)
(
    DEVHANDLE hDev,
    ULONG ulTimeOut
);


/*GMT_0016 7.1.11*/
typedef ULONG (DEVAPI *SKF_UnlockDev_PTR)
(
    DEVHANDLE hDev
);

/*GMT_0016 7.1.12*/
typedef ULONG (DEVAPI *SKF_Transmit_PTR)
(
    DEVHANDLE hDev,
    BYTE *pbCommand,
    ULONG ulCommandLen,
    BYTE *pbData,
    ULONG *pulDataLen
);

/*7.2 access control*/

/*GMT_0016 7.2.2*/
typedef ULONG (DEVAPI *SKF_ChangeDevAuthKey_PTR)
(
    DEVHANDLE hDev,
    BYTE *pbKeyValue,
    ULONG ulKeyLen
);

/*GMT_0016 7.2.3*/
typedef ULONG (DEVAPI *SKF_DevAuth_PTR)
(
    DEVHANDLE hDev,
    BYTE *pbAuthData,
    ULONG ulLen
);

/*GMT_0016 7.2.4*/
typedef ULONG (DEVAPI *SKF_ChangePIN_PTR)
(
    HAPPLICATION hApplication,
    ULONG ulPINType,
    LPSTR szOldPin,
    LPSTR szNewPin,
    ULONG *pulRetryCount
);

/*GMT_0016 7.2.5*/
typedef ULONG (DEVAPI *SKF_GetPINInfo_PTR)
(
    HAPPLICATION hApplication,
    ULONG ulPINType,
    ULONG *pulMaxRetryCount,
    ULONG *pulRemainRetryCount,
    BOOL *pbDefaultPin
);

/*GMT_0016 7.2.6*/
typedef ULONG (DEVAPI *SKF_VerifyPIN_PTR)
(
    HAPPLICATION hApplication,
    ULONG ulPINType,
    LPSTR szPIN,
    ULONG *pulRetryCount
);

/*GMT_0016 7.2.7*/
typedef ULONG (DEVAPI *SKF_UnblockPIN_PTR)
(
    HAPPLICATION hApplication,
    LPSTR szAdminPIN,
    LPSTR szNewUserPIN,
    ULONG *pulRetryCount
);

/*GMT_0016 7.2.8*/
typedef ULONG (DEVAPI *SKF_ClearSecureState_PTR)
(
    HAPPLICATION hApplication
);


/*7.3 Application manager*/


/*GMT_0016 7.3.2*/
typedef ULONG (DEVAPI *SKF_CreateApplication_PTR)
(
    DEVHANDLE hDev,
    LPSTR szAppName,
    LPSTR szAdminPin,
    DWORD dwAdminPinRetryCount,
    LPSTR szUserPin,
    DWORD dwUserPinRetryCount,
    DWORD dwCreateFileRigths,
    HAPPLICATION *phApplication
);

/*GMT_0016 7.3.3*/
typedef ULONG (DEVAPI *SKF_EnumApplication_PTR)
(
    DEVHANDLE hDev,
    LPSTR szAppName,
    ULONG *pulSize
);

/*GMT_0016 7.3.4*/
typedef ULONG (DEVAPI *SKF_DeleteApplication_PTR)
(
    DEVHANDLE hDev,
    LPSTR szAppName
);


/*GMT_0016 7.3.5*/
typedef ULONG (DEVAPI *SKF_OpenApplication_PTR)
(
    DEVHANDLE hDev,
    LPSTR szAppName,
    HAPPLICATION *phApplication
);


/*GMT_0016 7.3.6*/
typedef ULONG (DEVAPI *SKF_CloseApplication_PTR)
(
    HAPPLICATION hApplication
);

/*7.4 file manager*/


/*GMT_0016 7.4.2*/
typedef ULONG (DEVAPI *SKF_CreateFile_PTR)
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    ULONG ulFileSize,
    ULONG ulReadRights,
    ULONG ulWriteRights
);

/*GMT_0016 7.4.3*/
typedef ULONG (DEVAPI *SKF_DeleteFile_PTR)
(
    HAPPLICATION hApplication,
    LPSTR szFileName
);

/*GMT_0016 7.4.4*/
typedef ULONG (DEVAPI *SKF_EnumFiles_PTR)
(
    HAPPLICATION hApplication,
    LPSTR szFileList,
    ULONG *pulSize
);

/*GMT_0016 7.4.5*/
typedef ULONG (DEVAPI *SKF_GetFileInfo_PTR)
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    FILEATTRIBUTE *pFileInfo
);

/*GMT_0016 7.4.6*/
typedef ULONG (DEVAPI *SKF_ReadFile_PTR)
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    ULONG ulOffset,
    ULONG ulSize,
    BYTE *pbOutData,
    ULONG *pulOutLen
);

/*GMT_0016 7.4.7*/
typedef ULONG (DEVAPI *SKF_WriteFile_PTR)
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    LONG ulOffset,
    BYTE *pbData,
    ULONG ulSize
);

/*7.5 Container manager*/

/*GMT_0016 7.5.2*/
typedef ULONG (DEVAPI *SKF_CreateContainer_PTR)
(
    HAPPLICATION hApplication,
    LPSTR szContainerName,
    HCONTAINER *phContainer
);

/*GMT_0016 7.5.3*/
typedef ULONG (DEVAPI *SKF_DeleteContainter_PTR)
(
    HAPPLICATION hApplication,
    LPSTR szContainerName
);

/*GMT_0016 7.5.4*/
typedef ULONG (DEVAPI *SKF_OpenContainer_PTR)
(
    HAPPLICATION hApplication,
    LPSTR szContainerName,
    HCONTAINER *phContainer
);

/*GMT_0016 7.5.5*/
typedef ULONG (DEVAPI *SKF_CloseContainer_PTR)
(
    HCONTAINER hContainer
);

/*GMT_0016 7.5.6 missing?*/
typedef ULONG (DEVAPI *SKF_EnumContainer_PTR)
(
    HAPPLICATION hApplication,
    LPSTR szContainerName,
    ULONG *pulSize
);

/*GMT_0016 7.5.7*/
typedef ULONG (DEVAPI *SKF_GetContainerType_PTR)
(
    HCONTAINER hContainer,
    ULONG *pulContainerType
);

/*GMT_0016 7.5.8*/
typedef ULONG (DEVAPI *SKF_ImportCertificate_PTR)
(
    HCONTAINER hContainter,
    BOOL bSignFlag,
    BYTE *pbCert,
    ULONG ulCertLen
);

/*GMT_0016 7.5.9*/
typedef ULONG (DEVAPI *SKF_ExportCertificate_PTR)
(
    HCONTAINER hContainer,
    BOOL bSignFlag,
    BYTE *pbCert,
    ULONG *pulCertLen
);

/*crypto service*/

/*GMT_0016 7.6.2*/
typedef ULONG (DEVAPI *SKF_GenRandom_PTR)
(
    DEVHANDLE hDev,
    BYTE *pbRandom,
    ULONG ulRandomLen
);

/*GMT_0016 7.6.3*/
typedef ULONG (DEVAPI *SKF_GenExtRSAKey_PTR)
(
    DEVHANDLE hDev,
    ULONG ulBitsLen,
    RSAPRIVATEKEYBLOB *pBlob
);

/*GMT_0016 7.6.4*/
typedef ULONG (DEVAPI *SKF_GenRSAKeyPair_PTR)
(
    HCONTAINER hContainer,
    ULONG ulBitsLen,
    RSAPUBLICKEYBLOB *pBlob
);

/*GMT_0016 7.6.5*/
typedef ULONG (DEVAPI *SKF_ImportRSAKeyPair_PTR)
(
    HCONTAINER hContainer,
    ULONG ulSymAlgId,
    BYTE *pbWrappedKey,
    ULONG ulWrappedKeyLen,
    BYTE *pbEncryptedData,
    ULONG ulEncryptedDataLen   
);

/*GMT_0016 7.6.6*/
typedef ULONG (DEVAPI *SKF_RSASignData_PTR)
(
    HCONTAINER hContainer,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbSignature,
    ULONG *pulSignLen
);


/*GMT_0016 7.6.7*/
typedef ULONG (DEVAPI *SKF_RSAVerify_PTR)
(
    DEVHANDLE hDev,
    RSAPUBLICKEYBLOB *pRSAPubKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbSignature,
    ULONG ulSignLen
);

/*GMT_0016 7.6.8*/
typedef ULONG (DEVAPI *SKF_RSAExportSessionKey_PTR)
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    RSAPUBLICKEYBLOB *pPubKey,
    BYTE *pbData,
    ULONG *pulDataLen,
    HANDLE *phSessionKey
);

/*GMT_0016 7.6.9*/
typedef ULONG (DEVAPI *SKF_ExtRSAPubKeyOperation_PTR)
(
    DEVHANDLE hDev,
    RSAPUBLICKEYBLOB *pRSAPubKeyBlob,
    BYTE *pbInput,
    ULONG ulInputLen,
    BYTE *pbOutput,
    ULONG *pulOutputLen
);

/*GMT_0016 7.6.10*/
typedef ULONG (DEVAPI *SKF_ExtRSAPriKeyOperation_PTR)
(
    DEVHANDLE hDev,
    RSAPRIVATEKEYBLOB *pRSAPriKeyBlob,
    BYTE *pbInput,
    ULONG ulInputLen,
    BYTE *pbOutput,
    ULONG *pulOutputLen
);

/*GMT_0016 7.6.11*/
typedef ULONG (DEVAPI *SKF_GenECCKeyPair_PTR)
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    ECCPUBLICKEYBLOB *pBlob
);

/*GMT_0016 7.6.12*/
typedef ULONG (DEVAPI *SKF_ImportECCKeyPair_PTR)
(
    HCONTAINER hContainer,
    ENVELOPEDKEYBLOB *pEnvelopedKeyBlob
);

/*GMT_0016 7.6.13*/
typedef ULONG (DEVAPI *SKF_ECCSignData_PTR)
(
    HCONTAINER hContainer,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pSignature
);

/*GMT_0016 7.6.14*/
typedef ULONG (DEVAPI *SKF_ECCVerify_PTR)
(
    DEVHANDLE hDev,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pSignature
);

/*GMT_0016 7.6.15*/
typedef ULONG (DEVAPI *SKF_ECCExportSessionKey_PTR)
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    ECCPUBLICKEYBLOB *pPubKey,
    ECCCIPHERBLOB *pData,
    HANDLE *phSessionKey
);

/*GMT_0016 7.6.16*/
typedef ULONG (DEVAPI *SKF_ExtECCEncrypt_PTR)
(
    DEVHANDLE hDev,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    BYTE *pbPlainText,
    ULONG ulPlainTextLen,
    ECCCIPHERBLOB *pCipherText
);

/*GMT_0016 7.6.17*/
typedef ULONG (DEVAPI *SKF_ExtECCDecrypt_PTR)
(
    DEVHANDLE hDev,
    ECCPRIVATEKEYBLOB *pECCPriKeyBlob,
    ECCCIPHERBLOB *pCipherText,
    BYTE *pbPlainText,
    ULONG *ulPlainTextLen
);

/*GMT_0016 7.6.18*/
typedef ULONG (DEVAPI *SKF_ExtECCSign_PTR)
(
    DEVHANDLE hDev,
    ECCPRIVATEKEYBLOB *pECCPriKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pbSignature
);

/*GMT_0016 7.6.19*/
typedef ULONG (DEVAPI *SKF_ExtECCVerify_PTR)
(
    DEVHANDLE hDev,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pSignature
);

/*GMT_0016 7.6.20*/
typedef ULONG (DEVAPI *SKF_GenerateAgreementDataWithECC_PTR)
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    ECCPUBLICKEYBLOB *PTempECCPubKeyBlob,
    BYTE *pbID,
    ULONG ulIDLen,
    HANDLE *phAgreementHandle
);

/*GMT_0016 7.6.21*/
typedef ULONG (DEVAPI *SKF_GenerateAgreementDataAndKeyWithECC_PTR)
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
);

/*GMT_0016 7.6.22*/
typedef ULONG (DEVAPI *SKF_GenerateKeyWithECC_PTR)
(
    HANDLE hAgreementHandle,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    ECCPUBLICKEYBLOB *pTemECCPubKeyBlob,
    BYTE *pbID,
    ULONG ulIDLen,
    HANDLE *phKeyHandle
);


/*GMT_0016 7.6.23*/
typedef ULONG (DEVAPI *SKF_ExportPublicKey_PTR)
(
    HCONTAINER hContainer,
    BOOL bSignFlag,
    BYTE *pbBlob,
    ULONG *pulBlobLen
);

/*GMT_0016 7.6.24*/
typedef ULONG (DEVAPI *SKF_ImportSessionKey_PTR)
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    BYTE *pbWrapedData,
    ULONG ulWrapedLen,
    HANDLE *phKey
);

/*GMT_0016 7.6.25*/
typedef ULONG (DEVAPI *SKF_SetSymmKey_PTR)
(
    DEVHANDLE hDev,
    BYTE *pbKey,
    ULONG ulAlgID,
    HANDLE *phKey
);

/*GMT_0016 7.6.26*/
typedef ULONG (DEVAPI *SKF_EncryptInit_PTR)
(
    HANDLE hKey,
    BLOCKCIPHERPARAM EncryptParam
);

/*GMT_0016 7.6.27*/
typedef ULONG (DEVAPI *SKF_Encrypt_PTR)
(
    HANDLE hKey,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbEncryptedData,
    ULONG *pulEncryptedLen
);

/*GMT_0016 7.6.28*/
typedef ULONG (DEVAPI *SKF_EncryptUpdate_PTR)
(
    HANDLE hKey,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbEncryptedData,
    ULONG *pulEncryptedLen
);

/*GMT_0016 7.6.29*/
typedef ULONG (DEVAPI *SKF_EncryptFinal_PTR)
(
    HANDLE hKey,
    BYTE *pbEncryptedData,
    ULONG *pulEncryptedLen
);

/*GMT_0016 7.6.30*/
typedef ULONG (DEVAPI *SKF_DecryptInit_PTR)
(
    HANDLE hKey,
    BLOCKCIPHERPARAM DecryptParam
);

/*GMT_0016 7.6.31*/
typedef ULONG (DEVAPI *SKF_Decrypt_PTR)
(
    HANDLE hKey,
    BYTE *pbEncryptedData,
    ULONG ulEncryptedLen,
    BYTE *pbData,
    ULONG ulDataLen
);

/*GMT_0016 7.6.32*/
typedef ULONG (DEVAPI *SKF_DecryptUpdate_PTR)
(
    HANDLE hKey,
    BYTE *pbEncryptedData,
    ULONG ulEncryptedLen,
    BYTE *pbData,
    ULONG *pulDataLen
);

/*GMT_0016 7.6.33*/
typedef ULONG (DEVAPI *SKF_DecryptFinal_PTR)
(
    HANDLE hKey,
    BYTE *pbDecryptedData,
    ULONG *pulDecryptedLen
);

/*GMT_0016 7.6.34*/
typedef ULONG (DEVAPI *SKF_DigestInit_PTR)
(
    DEVHANDLE hDev,
    ULONG ulAlgID,
    ECCPUBLICKEYBLOB *pPubKey,
    unsigned char *pucID,
    ULONG ulIDLen,
    HANDLE *phHash
);

/*GMT_0016 7.6.35*/
typedef ULONG (DEVAPI *SKF_Digest_PTR)
(
    HANDLE hHash,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbHashData,
    ULONG *pulHashLen
);

/*GMT_0016 7.6.36*/
typedef ULONG (DEVAPI *SKF_DigestUpdate_PTR)
(
    HANDLE hHash,
    BYTE *pbData,
    ULONG ulDataLen
);

/*GMT_0016 7.6.37*/
typedef ULONG (DEVAPI *SKF_DigestFinal_PTR)
(
    HANDLE hHash,
    BYTE *pbHashData,
    ULONG *pulHashLen
);

/*GMT_0016 7.6.38*/
typedef ULONG (DEVAPI *SKF_MacInit_PTR)
(
    HANDLE hKey,
    BLOCKCIPHERPARAM *pMacParam,
    HANDLE *phMac
);

/*GMT_0016 7.6.39*/
typedef ULONG (DEVAPI *SKF_Mac_PTR)
(
    HANDLE hMac,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbMacData,
    ULONG *pulMacLen
);

/*GMT_0016 7.6.40*/
typedef ULONG (DEVAPI *SKF_MacUpdate_PTR)
(
    HANDLE hMac,
    BYTE *pbData,
    ULONG ulDataLen
);

/*GMT_0016 7.6.41*/
typedef ULONG (DEVAPI *SKF_MacFinal_PTR)
(
    HANDLE hMac,
    BYTE *pbMacData,
    ULONG *pulMacDataLen
);

/*GMT_0016 7.6.42*/
typedef ULONG (DEVAPI *SKF_CloseHandle_PTR)
(
    HANDLE hHandle
);





#endif /*__SKF_INT_H__*/