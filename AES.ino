
String encrypt(String inputText,String pubkey) {
    int bytesInputLength = inputText.length() + 1;
    byte bytesInput[bytesInputLength];
    inputText.getBytes(bytesInput, bytesInputLength);

    int outputLength = aesLib.get_cipher_length(bytesInputLength);
    byte bytesEncrypted[outputLength];

    //byte aesKey[] = { 23, 45, 56, 67, 67, 87, 98, 12, 32, 34, 45, 56, 67, 87, 65, 5 };
    byte aesIv[] = { 123, 43, 46, 89, 29, 187, 58, 213, 78, 50, 19, 106, 205, 1, 5, 7 };
    byte aesKey[16] ;//= {97, 98, 99, 118, 102, 114, 116, 121, 104, 117, 105, 107, 106, 54, 53, 35};

    String aesIvString = pubkey;
      //byte aesIv[16];

    for (int i = 0; i < 16; i++) {
        aesKey[i] = aesIvString[i]; // Store ASCII values of characters
    }

//    Serial.println("AES IV as byte array:");
//    for (int i = 0; i < 16; i++) {
//        Serial.print(aesKey[i]);
//        Serial.print(" ");
//    }



    aesLib.set_paddingmode((paddingMode)0);
    aesLib.encrypt(bytesInput, bytesInputLength, bytesEncrypted, aesKey, 16, aesIv);

    char base64EncodedOutput[base64_enc_len(outputLength)];
    base64_encode(base64EncodedOutput, (char *)bytesEncrypted, outputLength);

    return String(base64EncodedOutput);
}


String decrypt(String encryptedText,String pubkey) {
    // Calculate the required buffer size for decrypted data
    int outputLength = base64_dec_len(encryptedText.c_str(), encryptedText.length());
    byte bytesDecrypted[outputLength];

    // Convert base64 encoded string to bytes
    base64_decode((char *)bytesDecrypted, encryptedText.c_str(), encryptedText.length());

    // Define the AES key and IV
    byte aesIv[] = { 123, 43, 46, 89, 29, 187, 58, 213, 78, 50, 19, 106, 205, 1, 5, 7 };
    byte aesKey[16] ;//= {97, 98, 99, 118, 102, 114, 116, 121, 104, 117, 105, 107, 106, 54, 53, 35};

    String aesIvString = pubkey;

    // Convert the IV string to a byte array
    for (int i = 0; i < 16; i++) {
        aesKey[i] = aesIvString[i]; // Store ASCII values of characters
    }

    aesLib.set_paddingmode((paddingMode)0);
    aesLib.decrypt(bytesDecrypted, outputLength, bytesDecrypted, aesKey, 16, aesIv);

    // Convert decrypted bytes to a String
    String decryptedText = "";
    for (int i = 0; i < outputLength; i++) {
        decryptedText += (char)bytesDecrypted[i];
    }

    return decryptedText;
}



/*---------------------------------------------Bear SSL--------------------------*/

#ifndef ARDUINO_BEARSSL_CONFIG_H_
#define ARDUINO_BEARSSL_CONFIG_H_

/* Enabling this define allows the usage of ArduinoBearSSL without crypto chip. */
//#define ARDUINO_DISABLE_ECCX08

#endif /* ARDUINO_BEARSSL_CONFIG_H_ */

/*___________________________________________________________END_________________________________________________________________*/
