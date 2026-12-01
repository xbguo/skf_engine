/*
 * X-Macro registry: single source of truth for all SKF function signatures.
 * Auto-generated from original skf_int.h typedefs.
 *
 * Each entry: SKF_FUNCn(Name, (TYPE1, name1), (TYPE2, name2), ..., (TYPEn, namen))
 *   n = number of parameters (0..10)
 *   (TYPE, name) = "declaration" form; split macro pairs it into type-only / name-only
 *
 * Included 4 times by:
 *   include/skf.h          -> public function prototypes
 *   skf_wrapper/skf_int.h  -> enum IDs + function pointer typedefs
 *   skf_wrapper/skf.c      -> name table + wrapper dispatch
 */

/* 7.1 device manager */
SKF_FUNC3(SKF_WaitForDevEvent, (LPSTR, szDevName), (ULONG, pulDevNameLen), (ULONG, pulEvent))
SKF_FUNC0(SKF_CancelWaitForDevEvent)
SKF_FUNC3(SKF_EnumDev, (BOOL, bPresent), (LPSTR, szNameList), (ULONG *, pulSize))
SKF_FUNC2(SKF_ConnectDev, (LPSTR, szName), (DEVHANDLE *, phDev))
SKF_FUNC1(SKF_DisConnectDev, (DEVHANDLE, hDev))
SKF_FUNC2(SKF_GetDevState, (LPSTR, szDevName), (ULONG *, pulDevState))
SKF_FUNC2(SKF_SetLabel, (DEVHANDLE, hDev), (LPSTR, szLabel))
SKF_FUNC2(SKF_GetDevInfo, (DEVHANDLE, hDev), (DEVINFO *, pDevInfo))
SKF_FUNC2(SKF_LockDev, (DEVHANDLE, hDev), (ULONG, ulTimeOut))
SKF_FUNC1(SKF_UnlockDev, (DEVHANDLE, hDev))
SKF_FUNC5(SKF_Transmit, (DEVHANDLE, hDev), (BYTE *, pbCommand), (ULONG, ulCommandLen), (BYTE *, pbData), (ULONG *, pulDataLen))

/* 7.2 access control */
SKF_FUNC3(SKF_ChangeDevAuthKey, (DEVHANDLE, hDev), (BYTE *, pbKeyValue), (ULONG, ulKeyLen))
SKF_FUNC3(SKF_DevAuth, (DEVHANDLE, hDev), (BYTE *, pbAuthData), (ULONG, ulLen))
SKF_FUNC5(SKF_ChangePIN, (HAPPLICATION, hApplication), (ULONG, ulPINType), (LPSTR, szOldPin), (LPSTR, szNewPin), (ULONG *, pulRetryCount))
SKF_FUNC5(SKF_GetPINInfo, (HAPPLICATION, hApplication), (ULONG, ulPINType), (ULONG *, pulMaxRetryCount), (ULONG *, pulRemainRetryCount), (BOOL *, pbDefaultPin))
SKF_FUNC4(SKF_VerifyPIN, (HAPPLICATION, hApplication), (ULONG, ulPINType), (LPSTR, szPIN), (ULONG *, pulRetryCount))
SKF_FUNC4(SKF_UnblockPIN, (HAPPLICATION, hApplication), (LPSTR, szAdminPIN), (LPSTR, szNewUserPIN), (ULONG *, pulRetryCount))
SKF_FUNC1(SKF_ClearSecureState, (HAPPLICATION, hApplication))

/* 7.3 application manager */
SKF_FUNC8(SKF_CreateApplication, (DEVHANDLE, hDev), (LPSTR, szAppName), (LPSTR, szAdminPin), (DWORD, dwAdminPinRetryCount), (LPSTR, szUserPin), (DWORD, dwUserPinRetryCount), (DWORD, dwCreateFileRigths), (HAPPLICATION *, phApplication))
SKF_FUNC3(SKF_EnumApplication, (DEVHANDLE, hDev), (LPSTR, szAppName), (ULONG *, pulSize))
SKF_FUNC2(SKF_DeleteApplication, (DEVHANDLE, hDev), (LPSTR, szAppName))
SKF_FUNC3(SKF_OpenApplication, (DEVHANDLE, hDev), (LPSTR, szAppName), (HAPPLICATION *, phApplication))
SKF_FUNC1(SKF_CloseApplication, (HAPPLICATION, hApplication))

/* 7.4 file manager */
SKF_FUNC5(SKF_CreateFile, (HAPPLICATION, hApplication), (LPSTR, szFileName), (ULONG, ulFileSize), (ULONG, ulReadRights), (ULONG, ulWriteRights))
SKF_FUNC2(SKF_DeleteFile, (HAPPLICATION, hApplication), (LPSTR, szFileName))
SKF_FUNC3(SKF_EnumFiles, (HAPPLICATION, hApplication), (LPSTR, szFileList), (ULONG *, pulSize))
SKF_FUNC3(SKF_GetFileInfo, (HAPPLICATION, hApplication), (LPSTR, szFileName), (FILEATTRIBUTE *, pFileInfo))
SKF_FUNC6(SKF_ReadFile, (HAPPLICATION, hApplication), (LPSTR, szFileName), (ULONG, ulOffset), (ULONG, ulSize), (BYTE *, pbOutData), (ULONG *, pulOutLen))
SKF_FUNC5(SKF_WriteFile, (HAPPLICATION, hApplication), (LPSTR, szFileName), (LONG, ulOffset), (BYTE *, pbData), (ULONG, ulSize))

/* 7.5 container manager */
SKF_FUNC3(SKF_CreateContainer, (HAPPLICATION, hApplication), (LPSTR, szContainerName), (HCONTAINER *, phContainer))
SKF_FUNC2(SKF_DeleteContainer, (HAPPLICATION, hApplication), (LPSTR, szContainerName))
SKF_FUNC3(SKF_OpenContainer, (HAPPLICATION, hApplication), (LPSTR, szContainerName), (HCONTAINER *, phContainer))
SKF_FUNC1(SKF_CloseContainer, (HCONTAINER, hContainer))
SKF_FUNC3(SKF_EnumContainer, (HAPPLICATION, hApplication), (LPSTR, szContainerName), (ULONG *, pulSize))
SKF_FUNC2(SKF_GetContainerType, (HCONTAINER, hContainer), (ULONG *, pulContainerType))
SKF_FUNC4(SKF_ImportCertificate, (HCONTAINER, hContainter), (BOOL, bSignFlag), (BYTE *, pbCert), (ULONG, ulCertLen))
SKF_FUNC4(SKF_ExportCertificate, (HCONTAINER, hContainer), (BOOL, bSignFlag), (BYTE *, pbCert), (ULONG *, pulCertLen))

/* 7.6 crypto service */
SKF_FUNC3(SKF_GenRandom, (DEVHANDLE, hDev), (BYTE *, pbRandom), (ULONG, ulRandomLen))
SKF_FUNC3(SKF_GenExtRSAKey, (DEVHANDLE, hDev), (ULONG, ulBitsLen), (RSAPRIVATEKEYBLOB *, pBlob))
SKF_FUNC3(SKF_GenRSAKeyPair, (HCONTAINER, hContainer), (ULONG, ulBitsLen), (RSAPUBLICKEYBLOB *, pBlob))
SKF_FUNC6(SKF_ImportRSAKeyPair, (HCONTAINER, hContainer), (ULONG, ulSymAlgId), (BYTE *, pbWrappedKey), (ULONG, ulWrappedKeyLen), (BYTE *, pbEncryptedData), (ULONG, ulEncryptedDataLen))
SKF_FUNC5(SKF_RSASignData, (HCONTAINER, hContainer), (BYTE *, pbData), (ULONG, ulDataLen), (BYTE *, pbSignature), (ULONG *, pulSignLen))
SKF_FUNC6(SKF_RSAVerify, (DEVHANDLE, hDev), (RSAPUBLICKEYBLOB *, pRSAPubKeyBlob), (BYTE *, pbData), (ULONG, ulDataLen), (BYTE *, pbSignature), (ULONG, ulSignLen))
SKF_FUNC6(SKF_RSAExportSessionKey, (HCONTAINER, hContainer), (ULONG, ulAlgId), (RSAPUBLICKEYBLOB *, pPubKey), (BYTE *, pbData), (ULONG *, pulDataLen), (HANDLE *, phSessionKey))
SKF_FUNC6(SKF_ExtRSAPubKeyOperation, (DEVHANDLE, hDev), (RSAPUBLICKEYBLOB *, pRSAPubKeyBlob), (BYTE *, pbInput), (ULONG, ulInputLen), (BYTE *, pbOutput), (ULONG *, pulOutputLen))
SKF_FUNC6(SKF_ExtRSAPriKeyOperation, (DEVHANDLE, hDev), (RSAPRIVATEKEYBLOB *, pRSAPriKeyBlob), (BYTE *, pbInput), (ULONG, ulInputLen), (BYTE *, pbOutput), (ULONG *, pulOutputLen))
SKF_FUNC3(SKF_GenECCKeyPair, (HCONTAINER, hContainer), (ULONG, ulAlgId), (ECCPUBLICKEYBLOB *, pBlob))
SKF_FUNC2(SKF_ImportECCKeyPair, (HCONTAINER, hContainer), (ENVELOPEDKEYBLOB *, pEnvelopedKeyBlob))
SKF_FUNC4(SKF_ECCSignData, (HCONTAINER, hContainer), (BYTE *, pbData), (ULONG, ulDataLen), (ECCSIGNATUREBLOB *, pSignature))
SKF_FUNC5(SKF_ECCVerify, (DEVHANDLE, hDev), (ECCPUBLICKEYBLOB *, pECCPubKeyBlob), (BYTE *, pbData), (ULONG, ulDataLen), (ECCSIGNATUREBLOB *, pSignature))
SKF_FUNC5(SKF_ECCExportSessionKey, (HCONTAINER, hContainer), (ULONG, ulAlgId), (ECCPUBLICKEYBLOB *, pPubKey), (ECCCIPHERBLOB *, pData), (HANDLE *, phSessionKey))
SKF_FUNC5(SKF_ExtECCEncrypt, (DEVHANDLE, hDev), (ECCPUBLICKEYBLOB *, pECCPubKeyBlob), (BYTE *, pbPlainText), (ULONG, ulPlainTextLen), (ECCCIPHERBLOB *, pCipherText))
SKF_FUNC5(SKF_ExtECCDecrypt, (DEVHANDLE, hDev), (ECCPRIVATEKEYBLOB *, pECCPriKeyBlob), (ECCCIPHERBLOB *, pCipherText), (BYTE *, pbPlainText), (ULONG *, ulPlainTextLen))
SKF_FUNC5(SKF_ExtECCSign, (DEVHANDLE, hDev), (ECCPRIVATEKEYBLOB *, pECCPriKeyBlob), (BYTE *, pbData), (ULONG, ulDataLen), (ECCSIGNATUREBLOB *, pbSignature))
SKF_FUNC5(SKF_ExtECCVerify, (DEVHANDLE, hDev), (ECCPUBLICKEYBLOB *, pECCPubKeyBlob), (BYTE *, pbData), (ULONG, ulDataLen), (ECCSIGNATUREBLOB *, pSignature))
SKF_FUNC6(SKF_GenerateAgreementDataWithECC, (HCONTAINER, hContainer), (ULONG, ulAlgId), (ECCPUBLICKEYBLOB *, PTempECCPubKeyBlob), (BYTE *, pbID), (ULONG, ulIDLen), (HANDLE *, phAgreementHandle))
SKF_FUNC10(SKF_GenerateAgreementDataAndKeyWithECC, (HCONTAINER, hContainer), (ULONG, ulAlgId), (ECCPUBLICKEYBLOB *, pSponsorECCPubKeyBlob), (ECCPUBLICKEYBLOB *, pSponsorTempECCPubKeyBlob), (ECCPUBLICKEYBLOB *, pTempECCPubKeyBlob), (BYTE *, pbID), (ULONG, ulIDLen), (BYTE *, pbSponsorID), (ULONG, ulSponsorIDLen), (HANDLE *, phKeyHandle))
SKF_FUNC6(SKF_GenerateKeyWithECC, (HANDLE, hAgreementHandle), (ECCPUBLICKEYBLOB *, pECCPubKeyBlob), (ECCPUBLICKEYBLOB *, pTemECCPubKeyBlob), (BYTE *, pbID), (ULONG, ulIDLen), (HANDLE *, phKeyHandle))
SKF_FUNC4(SKF_ExportPublicKey, (HCONTAINER, hContainer), (BOOL, bSignFlag), (BYTE *, pbBlob), (ULONG *, pulBlobLen))
SKF_FUNC5(SKF_ImportSessionKey, (HCONTAINER, hContainer), (ULONG, ulAlgId), (BYTE *, pbWrapedData), (ULONG, ulWrapedLen), (HANDLE *, phKey))
SKF_FUNC4(SKF_SetSymmKey, (DEVHANDLE, hDev), (BYTE *, pbKey), (ULONG, ulAlgID), (HANDLE *, phKey))
SKF_FUNC2(SKF_EncryptInit, (HANDLE, hKey), (BLOCKCIPHERPARAM, EncryptParam))
SKF_FUNC5(SKF_Encrypt, (HANDLE, hKey), (BYTE *, pbData), (ULONG, ulDataLen), (BYTE *, pbEncryptedData), (ULONG *, pulEncryptedLen))
SKF_FUNC5(SKF_EncryptUpdate, (HANDLE, hKey), (BYTE *, pbData), (ULONG, ulDataLen), (BYTE *, pbEncryptedData), (ULONG *, pulEncryptedLen))
SKF_FUNC3(SKF_EncryptFinal, (HANDLE, hKey), (BYTE *, pbEncryptedData), (ULONG *, pulEncryptedLen))
SKF_FUNC2(SKF_DecryptInit, (HANDLE, hKey), (BLOCKCIPHERPARAM, DecryptParam))
SKF_FUNC5(SKF_Decrypt, (HANDLE, hKey), (BYTE *, pbEncryptedData), (ULONG, ulEncryptedLen), (BYTE *, pbData), (ULONG, ulDataLen))
SKF_FUNC5(SKF_DecryptUpdate, (HANDLE, hKey), (BYTE *, pbEncryptedData), (ULONG, ulEncryptedLen), (BYTE *, pbData), (ULONG *, pulDataLen))
SKF_FUNC3(SKF_DecryptFinal, (HANDLE, hKey), (BYTE *, pbDecryptedData), (ULONG *, pulDecryptedLen))
SKF_FUNC6(SKF_DigestInit, (DEVHANDLE, hDev), (ULONG, ulAlgID), (ECCPUBLICKEYBLOB *, pPubKey), (unsigned char *, pucID), (ULONG, ulIDLen), (HANDLE *, phHash))
SKF_FUNC5(SKF_Digest, (HANDLE, hHash), (BYTE *, pbData), (ULONG, ulDataLen), (BYTE *, pbHashData), (ULONG *, pulHashLen))
SKF_FUNC3(SKF_DigestUpdate, (HANDLE, hHash), (BYTE *, pbData), (ULONG, ulDataLen))
SKF_FUNC3(SKF_DigestFinal, (HANDLE, hHash), (BYTE *, pbHashData), (ULONG *, pulHashLen))
SKF_FUNC3(SKF_MacInit, (HANDLE, hKey), (BLOCKCIPHERPARAM *, pMacParam), (HANDLE *, phMac))
SKF_FUNC5(SKF_Mac, (HANDLE, hMac), (BYTE *, pbData), (ULONG, ulDataLen), (BYTE *, pbMacData), (ULONG *, pulMacLen))
SKF_FUNC3(SKF_MacUpdate, (HANDLE, hMac), (BYTE *, pbData), (ULONG, ulDataLen))
SKF_FUNC3(SKF_MacFinal, (HANDLE, hMac), (BYTE *, pbMacData), (ULONG *, pulMacDataLen))
SKF_FUNC1(SKF_CloseHandle, (HANDLE, hHandle))