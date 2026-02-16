String printSHA1(const char* str) {
  String sha1String = "";
  Serial.print("SHA1 of '");
  Serial.print(str);
  Serial.print("' is 0x");
  Serial.println("");
  SHA1c.beginHash();
  SHA1c.print(str);  
  SHA1c.endHash();
  sha1String = printSha1Result();
  return sha1String;
}

String printSha1Result()
{
  String sha1String = "";
  while (SHA1c.available()) {
    byte b = SHA1c.read();
    if (b < 16) {
      sha1String += "0";
    }
    sha1String += String(b, HEX);
  }
  sha1String.toUpperCase();
  return sha1String;

}

/*___________________________________________________________END_________________________________________________________________*/
