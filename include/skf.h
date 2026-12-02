#ifndef __SKF_H__
#define __SKF_H__

#ifdef __cplusplus
extern "C" {
#endif

/*GMT_0016 6.2*/
#ifdef _WIN32
#include <windows.h> /*Windows has the same type definition, does it satisfy GMT_0016 standard?*/
#else
#include <stdint.h> /*C99*/
/*basic type*/
typedef int8_t INT8;
typedef int16_t INT16;
typedef int32_t INT32;
typedef uint8_t UINT8;
typedef uint16_t UINT16;
typedef uint32_t UINT32;
typedef UINT32 BOOL; /*GMT_0016 define TRUE 0x00000001 and FALSE 0x00000000, does this hint BOOL bits width?*/
typedef UINT8 BYTE;
typedef UINT8 CHAR;
typedef INT16 SHORT;
typedef UINT16 USHORT;
typedef INT32 LONG;
typedef UINT32 ULONG;
typedef UINT32 UINT;
typedef UINT16 WORD;
typedef UINT32 DWORD;
typedef UINT32 FLAGS;
typedef CHAR *LPSTR;
typedef void *HANDLE;
#endif

typedef HANDLE DEVHANDLE;
typedef HANDLE HAPPLICATION;
typedef HANDLE HCONTAINER;

/*GMT_0016 6.3*/
#ifndef TRUE
#define TRUE 0x00000001
#endif

#ifndef FALSE
#define FALSE 0x00000000
#endif 

#ifdef _WIN32
#define DEVAPI __stdcall
#else
#define DEVAPI
#endif 

#define ADMIN_TYPE 0
#define USER_TYPE 1

#pragma pack(push,1)
/*GMT_0016 6.4.1*/
typedef struct Struct_Version
{
    BYTE major;
    BYTE minor;
} VERSION, *PVERSION;

/*GMT_0016 6.4.2*/
typedef struct Struct_DEVINFO
{
    VERSION Version;
    CHAR Manufacturer[64];
    CHAR Issuer[64];
    CHAR Label[32];
    CHAR SerialNumber[32];
    VERSION HWVersion;
    VERSION FirmwareVersion;
    ULONG AlgSymCap;
    ULONG AlgAsymCap;
    ULONG AlgHashCap;
    ULONG DevAuthAlgId;
    ULONG TotalSpace;
    ULONG FreeSpace;
    ULONG MaxECCBufferSize;
    ULONG MaxBufferSize;
    BYTE Reserved[64];
} DEVINFO, *PDEVINFO;

/*GMT_0016 6.4.3*/
#define MAX_RSA_MODULUS_LEN 256
#define MAX_RSA_EXPONENT_LEN 4
typedef struct Struct_RSAPUBLICKEYBLOB
{
    ULONG AlgID;
    ULONG BitLen;
    BYTE Modulus[MAX_RSA_MODULUS_LEN];
    BYTE PublicExponent[MAX_RSA_EXPONENT_LEN];
} RSAPUBLICKEYBLOB, *PRSAPUBLICKEYBLOB;

/*GMT_0016 6.4.4*/
typedef struct Struct_RSAPRIVATEKEYBLOB
{
    ULONG AlgID;
    ULONG BitLen;
    BYTE Modulus[MAX_RSA_MODULUS_LEN];
    BYTE PublicExponent[MAX_RSA_EXPONENT_LEN];
    BYTE PrivateExponent[MAX_RSA_MODULUS_LEN];
    BYTE Prime1[MAX_RSA_MODULUS_LEN / 2];
    BYTE Prime2[MAX_RSA_MODULUS_LEN / 2];
    BYTE Prime1Exponent[MAX_RSA_MODULUS_LEN / 2];
    BYTE Prime2Exponent[MAX_RSA_MODULUS_LEN / 2];
    BYTE Coefficient[MAX_RSA_MODULUS_LEN / 2];
} RSAPRIVATEKEYBLOB, *PRSAPRIVATEKEYBLOB;

/*GMT_0016 6.4.5*/
#define ECC_MAX_XCOORDINATE_BITS_LEN 512
#define ECC_MAX_YCOORDINATE_BITS_LEN 512
typedef struct Struct_ECCPUBLICKEYBLOB
{
    ULONG BitLen;
    BYTE XCoordinate[ECC_MAX_XCOORDINATE_BITS_LEN / 8];
    BYTE YCoordinate[ECC_MAX_YCOORDINATE_BITS_LEN / 8];
} ECCPUBLICKEYBLOB, *PECCPUBLICKEYBLOB;

/*GMT_0016 6.4.6*/
#define ECC_MAX_MODULUS_BITS_LEN 512
typedef struct Struct_ECCPRIVATEKEYBLOB
{
    ULONG BitLen;
    BYTE PrivateKey[ECC_MAX_MODULUS_BITS_LEN / 8];
} ECCPRIVATEKEYBLOB, *PECCPRIVATEKEYBLOB;

/*GMT_0016 6.4.7*/
typedef struct Struct_ECCCIPHERBLOB
{
    BYTE XCoordinate[ECC_MAX_XCOORDINATE_BITS_LEN / 8];
    BYTE YCoordinate[ECC_MAX_YCOORDINATE_BITS_LEN / 8];
    BYTE HASH[32];
    ULONG CipherLen;
    BYTE Cipher[1];
} ECCCIPHERBLOB, *PECCCIPHERBLOB;


/*GMT_0016 6.4.8*/
typedef struct Struct_ECCSIGNATUREBLOB
{
    BYTE r[ECC_MAX_XCOORDINATE_BITS_LEN / 8];
    BYTE s[ECC_MAX_XCOORDINATE_BITS_LEN / 8];
} ECCSIGNATUREBLOB, *PECCSIGNATUREBLOB;


/*GMT_0016 6.4.9*/
#define MAX_IV_LEN 32
typedef struct Struct_BLOCKCIPHERPARAM
{
    BYTE IV[MAX_IV_LEN];
    ULONG IVLen;
    ULONG PaddingType;
    ULONG FeedBitLen;
} BLOCKCIPHERPARAM, *PBLOCKCIPHERPARAM;

/*GMT_0016 6.4.10*/
typedef struct Struct_SKF_ENVELOPEDKEYBLOB
{
    ULONG Version;
    ULONG ulSymmAlgID;
    ULONG ulBits;
    BYTE cbEncryptedPriKey[64];
    ECCPUBLICKEYBLOB PubKey;
    ECCCIPHERBLOB ECCCipherBlob;
} ENVELOPEDKEYBLOB, *PENVELOPEDKEYBLOB;

/*GMT_0016 6.4.11*/
typedef struct Struct_FILEATTRIBUTE
{
    CHAR FileName[32];
    ULONG FileSize;
    ULONG ReadRights;
    ULONG WriteRights;
} FILEATTRIBUTE, *PFILEATTRIBUTE;

#pragma pack(pop)

/*GMT_0016 6.4.12*/
#define SECURE_NEVER_ACCOUNT    0x00000000
#define SECURE_ADM_ACCOUNT      0x00000001
#define SECURE_USER_ACCOUNT     0x00000010
#define SECURE_ANYONE_ACCOUNT   0x000000FF

/*GMT_0016 6.4.12*/
#define DEV_ABSENT_STATE        0x00000000
#define DEV_PRESENT_STATE       0x00000001
#define DEV_UNKNOWN_STATE       0x00000002

/*GMT_0016 7.5 Container Manager — SKF_GetContainerType 返回值*/
#define SKF_CONTAINER_TYPE_UNKNOWN  0x00000000
#define SKF_CONTAINER_TYPE_RSA      0x00000001
#define SKF_CONTAINER_TYPE_ECC      0x00000002
#define SKF_CONTAINER_TYPE_SM2      SKF_CONTAINER_TYPE_ECC


/* ===================================================================
 * Function prototypes — auto-generated from include/skf_funcs.inc
 *
 * Signature single source of truth: skf_funcs.inc
 * This block: generates public prototypes
 * skf_int.h: generates enum IDs + function pointer typedefs
 * skf.c:     generates name table + wrapper dispatch
 *
 * DO NOT hand-edit individual prototypes — edit skf_funcs.inc instead.
 * =================================================================== */
#include "skf_xmacro.h"

#define SKF_FUNC0(Name)                         ULONG DEVAPI Name(SKF_DECL_PARAMS_0());
#define SKF_FUNC1(Name, p1)                     ULONG DEVAPI Name(SKF_DECL_PARAMS_1(p1));
#define SKF_FUNC2(Name, p1, p2)                 ULONG DEVAPI Name(SKF_DECL_PARAMS_2(p1, p2));
#define SKF_FUNC3(Name, p1, p2, p3)             ULONG DEVAPI Name(SKF_DECL_PARAMS_3(p1, p2, p3));
#define SKF_FUNC4(Name, p1, p2, p3, p4)         ULONG DEVAPI Name(SKF_DECL_PARAMS_4(p1, p2, p3, p4));
#define SKF_FUNC5(Name, p1, p2, p3, p4, p5)     ULONG DEVAPI Name(SKF_DECL_PARAMS_5(p1, p2, p3, p4, p5));
#define SKF_FUNC6(Name, p1, p2, p3, p4, p5, p6) ULONG DEVAPI Name(SKF_DECL_PARAMS_6(p1, p2, p3, p4, p5, p6));
#define SKF_FUNC7(Name, p1, p2, p3, p4, p5, p6, p7) ULONG DEVAPI Name(SKF_DECL_PARAMS_7(p1, p2, p3, p4, p5, p6, p7));
#define SKF_FUNC8(Name, p1, p2, p3, p4, p5, p6, p7, p8) ULONG DEVAPI Name(SKF_DECL_PARAMS_8(p1, p2, p3, p4, p5, p6, p7, p8));
#define SKF_FUNC9(Name, p1, p2, p3, p4, p5, p6, p7, p8, p9) ULONG DEVAPI Name(SKF_DECL_PARAMS_9(p1, p2, p3, p4, p5, p6, p7, p8, p9));
#define SKF_FUNC10(Name, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10) ULONG DEVAPI Name(SKF_DECL_PARAMS_10(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10));

#include "skf_funcs.inc"

#undef SKF_FUNC0
#undef SKF_FUNC1
#undef SKF_FUNC2
#undef SKF_FUNC3
#undef SKF_FUNC4
#undef SKF_FUNC5
#undef SKF_FUNC6
#undef SKF_FUNC7
#undef SKF_FUNC8
#undef SKF_FUNC9
#undef SKF_FUNC10

/*
 * Legacy hand-written prototypes below — preserved as reference only.
 * Disabled via #if 0 so the auto-generated block above is authoritative.
 */
#if 0

/*7.1 device mananger*/

/*GMT_0016 7.1.2*/
ULONG DEVAPI SKF_WaitForDevEvent
(
    LPSTR szDevName,
    ULONG pulDevNameLen,
    ULONG pulEvent
);

/*GMT_0016 7.1.3*/
ULONG DEVAPI SKF_CancelWaitForDevEvent();

/*GMT_0016 7.1.4*/
ULONG DEVAPI SKF_EnumDev
(
    BOOL bPresent,
    LPSTR szNameList,
    ULONG *pulSize
);

/*GMT_0016 7.1.5*/
ULONG DEVAPI SKF_ConnectDev
(
    LPSTR szName,
    DEVHANDLE *phDev
);

/*GMT_0016 7.1.6*/
ULONG DEVAPI SKF_DisConnectDev
(
    DEVHANDLE hDev
);


/*GMT_0016 7.1.7*/
ULONG DEVAPI SKF_GetDevState
(
    LPSTR szDevName,
    ULONG *pulDevState
);

/*GMT_0016 7.1.8*/
ULONG DEVAPI SKF_SetLabel
(
    DEVHANDLE hDev,
    LPSTR szLabel
);


/*GMT_0016 7.1.9*/
ULONG DEVAPI SKF_GetDevInfo
(
    DEVHANDLE hDev,
    DEVINFO * pDevInfo
);

/*GMT_0016 7.1.10*/
ULONG DEVAPI SKF_LockDev
(
    DEVHANDLE hDev,
    ULONG ulTimeOut
);


/*GMT_0016 7.1.11*/
ULONG DEVAPI SKF_UnlockDev
(
    DEVHANDLE hDev
);

/*GMT_0016 7.1.12*/
ULONG DEVAPI SKF_Transmit
(
    DEVHANDLE hDev,
    BYTE *pbCommand,
    ULONG ulCommandLen,
    BYTE *pbData,
    ULONG *pulDataLen
);

/*7.2 access control*/

/*GMT_0016 7.2.2*/
ULONG DEVAPI SKF_ChangeDevAuthKey
(
    DEVHANDLE hDev,
    BYTE *pbKeyValue,
    ULONG ulKeyLen
);

/*GMT_0016 7.2.3*/
ULONG DEVAPI SKF_DevAuth
(
    DEVHANDLE hDev,
    BYTE *pbAuthData,
    ULONG ulLen
);

/*GMT_0016 7.2.4*/
ULONG DEVAPI SKF_ChangePIN
(
    HAPPLICATION hApplication,
    ULONG ulPINType,
    LPSTR szOldPin,
    LPSTR szNewPin,
    ULONG *pulRetryCount
);

/*GMT_0016 7.2.5*/
ULONG DEVAPI SKF_GetPINInfo
(
    HAPPLICATION hApplication,
    ULONG ulPINType,
    ULONG *pulMaxRetryCount,
    ULONG *pulRemainRetryCount,
    BOOL *pbDefaultPin
);

/*GMT_0016 7.2.6*/
ULONG DEVAPI SKF_VerifyPIN
(
    HAPPLICATION hApplication,
    ULONG ulPINType,
    LPSTR szPIN,
    ULONG *pulRetryCount
);

/*GMT_0016 7.2.7*/
ULONG DEVAPI SKF_UnblockPIN
(
    HAPPLICATION hApplication,
    LPSTR szAdminPIN,
    LPSTR szNewUserPIN,
    ULONG *pulRetryCount
);

/*GMT_0016 7.2.8*/
ULONG DEVAPI SKF_ClearSecureState
(
    HAPPLICATION hApplication
);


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
);

/*GMT_0016 7.3.3*/
ULONG DEVAPI SKF_EnumApplication
(
    DEVHANDLE hDev,
    LPSTR szAppName,
    ULONG *pulSize
);

/*GMT_0016 7.3.4*/
ULONG DEVAPI SKF_DeleteApplication
(
    DEVHANDLE hDev,
    LPSTR szAppName
);


/*GMT_0016 7.3.5*/
ULONG DEVAPI SKF_OpenApplication
(
    DEVHANDLE hDev,
    LPSTR szAppName,
    HAPPLICATION *phApplication
);


/*GMT_0016 7.3.6*/
ULONG DEVAPI SKF_CloseApplication
(
    HAPPLICATION hApplication
);

/*7.4 file manager*/


/*GMT_0016 7.4.2*/
ULONG DEVAPI SKF_CreateFile
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    ULONG ulFileSize,
    ULONG ulReadRights,
    ULONG ulWriteRights
);

/*GMT_0016 7.4.3*/
ULONG DEVAPI SKF_DeleteFile
(
    HAPPLICATION hApplication,
    LPSTR szFileName
);

/*GMT_0016 7.4.4*/
ULONG DEVAPI SKF_EnumFiles
(
    HAPPLICATION hApplication,
    LPSTR szFileList,
    ULONG *pulSize
);

/*GMT_0016 7.4.5*/
ULONG DEVAPI SKF_GetFileInfo
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    FILEATTRIBUTE *pFileInfo
);

/*GMT_0016 7.4.6*/
ULONG DEVAPI SKF_ReadFile
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    ULONG ulOffset,
    ULONG ulSize,
    BYTE *pbOutData,
    ULONG *pulOutLen
);

/*GMT_0016 7.4.7*/
ULONG DEVAPI SKF_WriteFile
(
    HAPPLICATION hApplication,
    LPSTR szFileName,
    LONG ulOffset,
    BYTE *pbData,
    ULONG ulSize
);

/*7.5 Container manager*/

/*GMT_0016 7.5.2*/
ULONG DEVAPI SKF_CreateContainer
(
    HAPPLICATION hApplication,
    LPSTR szContainerName,
    HCONTAINER *phContainer
);

/*GMT_0016 7.5.3*/
ULONG DEVAPI SKF_DeleteContainer
(
    HAPPLICATION hApplication,
    LPSTR szContainerName
);

/*GMT_0016 7.5.4*/
ULONG DEVAPI SKF_OpenContainer
(
    HAPPLICATION hApplication,
    LPSTR szContainerName,
    HCONTAINER *phContainer
);

/*GMT_0016 7.5.5*/
ULONG DEVAPI SKF_CloseContainer
(
    HCONTAINER hContainer
);

/*GMT_0016 7.5.6 missing?*/
ULONG DEVAPI SKF_EnumContainer
(
    HAPPLICATION hApplication,
    LPSTR szContainerName,
    ULONG *pulSize
);

/*GMT_0016 7.5.7*/
ULONG DEVAPI SKF_GetContainerType
(
    HCONTAINER hContainer,
    ULONG *pulContainerType
);

/*GMT_0016 7.5.8*/
ULONG DEVAPI SKF_ImportCertificate
(
    HCONTAINER hContainter,
    BOOL bSignFlag,
    BYTE *pbCert,
    ULONG ulCertLen
);

/*GMT_0016 7.5.9*/
ULONG DEVAPI SKF_ExportCertificate
(
    HCONTAINER hContainer,
    BOOL bSignFlag,
    BYTE *pbCert,
    ULONG *pulCertLen
);

/*crypto service*/

/*GMT_0016 7.6.2*/
ULONG DEVAPI SKF_GenRandom
(
    DEVHANDLE hDev,
    BYTE *pbRandom,
    ULONG ulRandomLen
);

/*GMT_0016 7.6.3*/
ULONG DEVAPI SKF_GenExtRSAKey
(
    DEVHANDLE hDev,
    ULONG ulBitsLen,
    RSAPRIVATEKEYBLOB *pBlob
);

/*GMT_0016 7.6.4*/
ULONG DEVAPI SKF_GenRSAKeyPair
(
    HCONTAINER hContainer,
    ULONG ulBitsLen,
    RSAPUBLICKEYBLOB *pBlob
);

/*GMT_0016 7.6.5*/
ULONG DEVAPI SKF_ImportRSAKeyPair
(
    HCONTAINER hContainer,
    ULONG ulSymAlgId,
    BYTE *pbWrappedKey,
    ULONG ulWrappedKeyLen,
    BYTE *pbEncryptedData,
    ULONG ulEncryptedDataLen   
);

/*GMT_0016 7.6.6*/
ULONG DEVAPI SKF_RSASignData
(
    HCONTAINER hContainer,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbSignature,
    ULONG *pulSignLen
);


/*GMT_0016 7.6.7*/
ULONG DEVAPI SKF_RSAVerify
(
    DEVHANDLE hDev,
    RSAPUBLICKEYBLOB *pRSAPubKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbSignature,
    ULONG ulSignLen
);

/*GMT_0016 7.6.8*/
ULONG DEVAPI SKF_RSAExportSessionKey
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    RSAPUBLICKEYBLOB *pPubKey,
    BYTE *pbData,
    ULONG *pulDataLen,
    HANDLE *phSessionKey
);

/*GMT_0016 7.6.9*/
ULONG DEVAPI SKF_ExtRSAPubKeyOperation
(
    DEVHANDLE hDev,
    RSAPUBLICKEYBLOB *pRSAPubKeyBlob,
    BYTE *pbInput,
    ULONG ulInputLen,
    BYTE *pbOutput,
    ULONG *pulOutputLen
);

/*GMT_0016 7.6.10*/
ULONG DEVAPI SKF_ExtRSAPriKeyOperation
(
    DEVHANDLE hDev,
    RSAPRIVATEKEYBLOB *pRSAPriKeyBlob,
    BYTE *pbInput,
    ULONG ulInputLen,
    BYTE *pbOutput,
    ULONG *pulOutputLen
);

/*GMT_0016 7.6.11*/
ULONG DEVAPI SKF_GenECCKeyPair
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    ECCPUBLICKEYBLOB *pBlob
);

/*GMT_0016 7.6.12*/
ULONG DEVAPI SKF_ImportECCKeyPair
(
    HCONTAINER hContainer,
    ENVELOPEDKEYBLOB *pEnvelopedKeyBlob
);

/*GMT_0016 7.6.13*/
ULONG DEVAPI SKF_ECCSignData
(
    HCONTAINER hContainer,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pSignature
);

/*GMT_0016 7.6.14*/
ULONG DEVAPI SKF_ECCVerify
(
    DEVHANDLE hDev,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pSignature
);

/*GMT_0016 7.6.15*/
ULONG DEVAPI SKF_ECCExportSessionKey
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    ECCPUBLICKEYBLOB *pPubKey,
    ECCCIPHERBLOB *pData,
    HANDLE *phSessionKey
);

/*GMT_0016 7.6.16*/
ULONG DEVAPI SKF_ExtECCEncrypt
(
    DEVHANDLE hDev,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    BYTE *pbPlainText,
    ULONG ulPlainTextLen,
    ECCCIPHERBLOB *pCipherText
);

/*GMT_0016 7.6.17*/
ULONG DEVAPI SKF_ExtECCDecrypt
(
    DEVHANDLE hDev,
    ECCPRIVATEKEYBLOB *pECCPriKeyBlob,
    ECCCIPHERBLOB *pCipherText,
    BYTE *pbPlainText,
    ULONG *ulPlainTextLen
);

/*GMT_0016 7.6.18*/
ULONG DEVAPI SKF_ExtECCSign
(
    DEVHANDLE hDev,
    ECCPRIVATEKEYBLOB *pECCPriKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pbSignature
);

/*GMT_0016 7.6.19*/
ULONG DEVAPI SKF_ExtECCVerify
(
    DEVHANDLE hDev,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    BYTE *pbData,
    ULONG ulDataLen,
    ECCSIGNATUREBLOB *pSignature
);

/*GMT_0016 7.6.20*/
ULONG DEVAPI SKF_GenerateAgreementDataWithECC
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    ECCPUBLICKEYBLOB *PTempECCPubKeyBlob,
    BYTE *pbID,
    ULONG ulIDLen,
    HANDLE *phAgreementHandle
);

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
);

/*GMT_0016 7.6.22*/
ULONG DEVAPI SKF_GenerateKeyWithECC
(
    HANDLE hAgreementHandle,
    ECCPUBLICKEYBLOB *pECCPubKeyBlob,
    ECCPUBLICKEYBLOB *pTemECCPubKeyBlob,
    BYTE *pbID,
    ULONG ulIDLen,
    HANDLE *phKeyHandle
);


/*GMT_0016 7.6.23*/
ULONG DEVAPI SKF_ExportPublicKey
(
    HCONTAINER hContainer,
    BOOL bSignFlag,
    BYTE *pbBlob,
    ULONG *pulBlobLen
);

/*GMT_0016 7.6.24*/
ULONG DEVAPI SKF_ImportSessionKey
(
    HCONTAINER hContainer,
    ULONG ulAlgId,
    BYTE *pbWrapedData,
    ULONG ulWrapedLen,
    HANDLE *phKey
);

/*GMT_0016 7.6.25*/
ULONG DEVAPI SKF_SetSymmKey
(
    DEVHANDLE hDev,
    BYTE *pbKey,
    ULONG ulAlgID,
    HANDLE *phKey
);

/*GMT_0016 7.6.26*/
ULONG DEVAPI SKF_EncryptInit
(
    HANDLE hKey,
    BLOCKCIPHERPARAM EncryptParam
);

/*GMT_0016 7.6.27*/
ULONG DEVAPI SKF_Encrypt
(
    HANDLE hKey,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbEncryptedData,
    ULONG *pulEncryptedLen
);

/*GMT_0016 7.6.28*/
ULONG DEVAPI SKF_EncryptUpdate
(
    HANDLE hKey,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbEncryptedData,
    ULONG *pulEncryptedLen
);

/*GMT_0016 7.6.29*/
ULONG DEVAPI SKF_EncryptFinal
(
    HANDLE hKey,
    BYTE *pbEncryptedData,
    ULONG *pulEncryptedLen
);

/*GMT_0016 7.6.30*/
ULONG DEVAPI SKF_DecryptInit
(
    HANDLE hKey,
    BLOCKCIPHERPARAM DecryptParam
);

/*GMT_0016 7.6.31*/
ULONG DEVAPI SKF_Decrypt
(
    HANDLE hKey,
    BYTE *pbEncryptedData,
    ULONG ulEncryptedLen,
    BYTE *pbData,
    ULONG ulDataLen
);

/*GMT_0016 7.6.32*/
ULONG DEVAPI SKF_DecryptUpdate
(
    HANDLE hKey,
    BYTE *pbEncryptedData,
    ULONG ulEncryptedLen,
    BYTE *pbData,
    ULONG *pulDataLen
);

/*GMT_0016 7.6.33*/
ULONG DEVAPI SKF_DecryptFinal
(
    HANDLE hKey,
    BYTE *pbDecryptedData,
    ULONG *pulDecryptedLen
);

/*GMT_0016 7.6.34*/
ULONG DEVAPI SKF_DigestInit
(
    DEVHANDLE hDev,
    ULONG ulAlgID,
    ECCPUBLICKEYBLOB *pPubKey,
    unsigned char *pucID,
    ULONG ulIDLen,
    HANDLE *phHash
);

/*GMT_0016 7.6.35*/
ULONG DEVAPI SKF_Digest
(
    HANDLE hHash,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbHashData,
    ULONG *pulHashLen
);

/*GMT_0016 7.6.36*/
ULONG DEVAPI SKF_DigestUpdate
(
    HANDLE hHash,
    BYTE *pbData,
    ULONG ulDataLen
);

/*GMT_0016 7.6.37*/
ULONG DEVAPI SKF_DigestFinal
(
    HANDLE hHash,
    BYTE *pbHashData,
    ULONG *pulHashLen
);

/*GMT_0016 7.6.38*/
ULONG DEVAPI SKF_MacInit
(
    HANDLE hKey,
    BLOCKCIPHERPARAM *pMacParam,
    HANDLE *phMac
);

/*GMT_0016 7.6.39*/
ULONG DEVAPI SKF_Mac
(
    HANDLE hMac,
    BYTE *pbData,
    ULONG ulDataLen,
    BYTE *pbMacData,
    ULONG *pulMacLen
);

/*GMT_0016 7.6.40*/
ULONG DEVAPI SKF_MacUpdate
(
    HANDLE hMac,
    BYTE *pbData,
    ULONG ulDataLen
);

/*GMT_0016 7.6.41*/
ULONG DEVAPI SKF_MacFinal
(
    HANDLE hMac,
    BYTE *pbMacData,
    ULONG *pulMacDataLen
);

/*GMT_0016 7.6.42*/
ULONG DEVAPI SKF_CloseHandle
(
    HANDLE hHandle
);
#endif /* 0 — legacy hand-written prototypes disabled */


/*GMT_0016 appendix A*/

#define SAR_OK                  0x00000000
#define SAR_FAIL                0x0A000001
#define SAR_UNKNOWNERR          0x0A000002
#define SAR_NOTSUPPORTYETERR    0x0A000003
#define SAR_FILEERR             0x0A000004
#define SAR_INVALIDHANDLEERR    0x0A000005
#define SAR_INVALIDPARAMETER    0x0A000006
#define SAR_READFILEERR         0x0A000007
#define SAR_WRITEFILEERR        0x0A000008
#define SAR_NAMELENERR          0x0A000009
#define SAR_KEYUSAGEERR         0x0A00000A
#define SAR_MODULUSLENERR       0x0A00000B
#define SAR_NOTINITIALIZEERR    0x0A00000C
#define SAR_OBJERR              0x0A00000D
#define SAR_MEMORYERR           0x0A00000E
#define SAR_TIMEOUTERR          0x0A00000F
#define SAR_INDATALENERR        0x0A000010
#define SAR_INDATAERR           0x0A000011
#define SAR_GENRANDERR          0x0A000012
#define SAR_HASHOBJERR          0x0A000013
#define SAR_HASHERR             0x0A000014
#define SAR_GENRSAKEYERR        0x0A000015
#define SAR_RSAMODULUSLENERR    0x0A000016
#define SAR_CSPIMPRTPUBKEYERR   0x0A000017
#define SAR_RSAENCERR           0x0A000018
#define SAR_RSADECERR           0x0A000019
#define SAR_HASHNOTEQUALERR     0x0A00001A
#define SAR_KEYNOTFOUNDERR      0x0A00001B
#define SAR_CERTNOTFOUNDERR     0x0A00001C
#define SAR_NOTEXPORTERR        0x0A00001D
#define SAR_DECRYPTPADERR       0x0A00001E
#define SAR_MACLENERR           0x0A00001F
#define SAR_BUFFER_TOO_SMALL    0x0A000020
#define SAR_KEYINFOTYPEERR      0x0A000021
#define SAR_NOT_EVENTERR        0x0A000022
#define SAR_DEVICE_REMOVED      0x0A000023
#define SAR_PIN_INCORRECT       0x0A000024
#define SAR_PIN_LOCKED          0x0A000025
#define SAR_PIN_INVALID         0x0A000026
#define SAR_PIN_LEN_RANGE       0x0A000027
#define SAR_USER_ALREADY_LOGGED_IN  0x0A000028
#define SAR_USER_PIN_NOT_INITIALIZED    0x0A000029
#define SAR_USER_TYPE_INVALID   0x0A00002A
#define SAR_APPLICATION_NAME_INVALID    0x0A00002B
#define SAR_APPLICATION_EXIST   0x0A00002C
#define SAR_USER_NOT_LOGGED_IN  0x0A00002D
#define SAR_APPLICATION_NOT_EXIST   0x0A00002E
#define SAR_FILE_ALREADY_EXIST  0x0A00002F
#define SAR_NO_ROOM             0x0A000030
#define SAR_FILE_NOT_EXIST      0x0A000031
#define SAR_REACH_MAX_CONTAINER_COUNT   0x0A000032


#include "skf_ext.h"

#ifdef __cplusplus
}
#endif

#endif /*__SKF_H__*/