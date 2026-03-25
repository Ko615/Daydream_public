




String getUserId() {
  if (LittleFS.exists(ID_FILE)) {
    File file = LittleFS.open(ID_FILE, "r");
    if (file) {
      DynamicJsonDocument doc(256);
      DeserializationError error = deserializeJson(doc, file);
      file.close();

      if (!error && doc.containsKey("user_id")) {
        String userId = doc["user_id"].as<String>();
        if (userId.length() > 0) {
          return userId;
        }
      }
    }
  }

  return "newuser";
}


String getConversationId() {
  if (LittleFS.exists(ID_FILE)) {
    File file = LittleFS.open(ID_FILE, "r");
    if (file) {
      DynamicJsonDocument doc(256);
      DeserializationError error = deserializeJson(doc, file);
      file.close();

      if (!error && doc.containsKey("conversation_id")) {
        return doc["conversation_id"].as<String>();
      }
    }
  }
  return "";
}


String getUsername() {
  if (LittleFS.exists(ID_FILE)) {
    File file = LittleFS.open(ID_FILE, "r");
    if (file) {
      DynamicJsonDocument doc(256);
      DeserializationError error = deserializeJson(doc, file);
      file.close();

      if (!error && doc.containsKey("username")) {
        return doc["username"].as<String>();
      }
    }
  }
  return "";
}


bool saveUserId(String userId) {
  if (LittleFS.exists(ID_FILE)) {

    return false;
  }

  DynamicJsonDocument doc(256);
  doc["user_id"] = userId;
  doc["conversation_id"] = "";
  doc["username"] = "";

  File file = LittleFS.open(ID_FILE, "w");
  if (file) {
    serializeJson(doc, file);
    file.close();
    #ifdef NODEMCU_DEBUG
      Serial.println("新しいユーザーIDを保存しました: " + userId);
    #endif
    return true;
  } else {
    #ifdef NODEMCU_DEBUG
      Serial.println("ユーザーIDファイル保存エラー");
    #endif
    return false;
  }
}


bool saveConversationId(String conversationId) {
  if (!LittleFS.exists(ID_FILE)) {
    #ifdef NODEMCU_DEBUG
      Serial.println("id.jsonが存在しません");
    #endif
    return false;
  }


  File file = LittleFS.open(ID_FILE, "r");
  DynamicJsonDocument doc(256);
  DeserializationError error = deserializeJson(doc, file);
  file.close();

  if (error) {
    #ifdef NODEMCU_DEBUG
      Serial.println("id.json読み込みエラー");
    #endif
    return false;
  }


  if (doc.containsKey("conversation_id") && doc["conversation_id"].as<String>().length() > 0) {
    #ifdef NODEMCU_DEBUG
      Serial.println("conversation_idは既に設定されています");
    #endif
    return false;
  }


  doc["conversation_id"] = conversationId;


  file = LittleFS.open(ID_FILE, "w");
  if (file) {
    serializeJson(doc, file);
    file.close();
    #ifdef NODEMCU_DEBUG
      Serial.println("conversation_idを保存しました: " + conversationId);
    #endif
    return true;
  } else {
    #ifdef NODEMCU_DEBUG
      Serial.println("conversation_id保存エラー");
    #endif
    return false;
  }
}


bool saveUsername(String username) {
  if (!LittleFS.exists(ID_FILE)) {
    #ifdef NODEMCU_DEBUG
      Serial.println("id.jsonが存在しません");
    #endif
    return false;
  }


  File file = LittleFS.open(ID_FILE, "r");
  DynamicJsonDocument doc(256);
  DeserializationError error = deserializeJson(doc, file);
  file.close();

  if (error) {
    #ifdef NODEMCU_DEBUG
      Serial.println("id.json読み込みエラー");
    #endif
    return false;
  }


  doc["username"] = username;


  file = LittleFS.open(ID_FILE, "w");
  if (file) {
    serializeJson(doc, file);
    file.close();
    #ifdef NODEMCU_DEBUG
      Serial.println("usernameを保存しました: " + username);
    #endif
    return true;
  } else {
    #ifdef NODEMCU_DEBUG
      Serial.println("username保存エラー");
    #endif
    return false;
  }
}




void saveMessage(String message) {
  File file = LittleFS.open(ANSWERS_FILE, "a");
  if (!file) {
    #ifdef NODEMCU_DEBUG
      Serial.println("メッセージ保存ファイルを開けません");
    #endif
    return;
  }

  uint16_t len = message.length();
  file.write((uint8_t*)&len, sizeof(len));
  file.print(message);
  file.close();

  #ifdef NODEMCU_DEBUG
    Serial.println("メッセージを保存しました (" + String(len) + " bytes)");
  #endif
}


int getMessageCount() {
  if (!LittleFS.exists(ANSWERS_FILE)) return 0;

  File file = LittleFS.open(ANSWERS_FILE, "r");
  if (!file) return 0;

  int count = 0;
  while (file.available() >= (int)sizeof(uint16_t)) {
    uint16_t len;
    if (file.read((uint8_t*)&len, sizeof(len)) != sizeof(len)) break;
    file.seek(file.position() + len);
    count++;
  }
  file.close();
  return count;
}


void displaySavedMessages() {
  #ifdef NODEMCU_DEBUG
    Serial.println("=== 保存されたメッセージ ===");

    if (!LittleFS.exists(ANSWERS_FILE)) {
      Serial.println("メッセージはありません。");
      Serial.println("==========================");
      return;
    }

    File file = LittleFS.open(ANSWERS_FILE, "r");
    if (!file) {
      Serial.println("ファイルを開けません。");
      Serial.println("==========================");
      return;
    }

    int i = 0;
    while (file.available() >= (int)sizeof(uint16_t)) {
      uint16_t len;
      if (file.read((uint8_t*)&len, sizeof(len)) != sizeof(len)) break;

      if (len > 0) {
        char* buf = (char*)malloc(len + 1);
        if (buf) {
          file.readBytes(buf, len);
          buf[len] = '\0';
          Serial.println("メッセージ " + String(i) + ": " + String(buf));
          free(buf);
        } else {
          Serial.println("メッセージ " + String(i) + ": (メモリ不足)");
          file.seek(file.position() + len);
        }
      } else {
        Serial.println("メッセージ " + String(i) + ": (空)");
      }
      i++;
    }

    if (i == 0) {
      Serial.println("メッセージはありません。");
    }

    file.close();
    Serial.println("==========================");
  #endif
}


void callDifyAPI(String query) {
  callDifyAPI(query, false);
}


void callDifyAPI(String query, bool isUsernameAuth) {
  if (WiFi.status() != WL_CONNECTED) {
    #ifdef NODEMCU_DEBUG
      Serial.println("Wi-Fi接続がありません");
    #endif
    return;
  }


  String currentUserId = getUserId();
  String currentConversationId = getConversationId();
  bool isFirstCall = (currentUserId == "newuser");
  bool isSecondCall = (currentUserId != "newuser" && currentConversationId.length() == 0);

  #ifdef NODEMCU_DEBUG
    Serial.println("=== HTTP接続準備 ===");
    Serial.println("Free Heap before client init: " + String(ESP.getFreeHeap()));
  #endif

  WiFiClientSecure client;
  HTTPClient http;


  client.setInsecure();
  client.setBufferSizes(4096, 1024);

  #ifdef NODEMCU_DEBUG
    Serial.println("Free Heap after client init: " + String(ESP.getFreeHeap()));
  #endif

  if (!http.begin(client, apiUrl)) {
    #ifdef NODEMCU_DEBUG
      Serial.println("HTTP初期化失敗");
    #endif
    return;
  }


  http.setTimeout(30000);
  client.setTimeout(30000);


  http.addHeader("Authorization", apiToken);
  http.addHeader("Content-Type", "application/json");


  DynamicJsonDocument doc(1024);
  JsonObject inputs = doc.createNestedObject("inputs");
  doc["query"] = query;
  doc["response_mode"] = "blocking";
  doc["conversation_id"] = currentConversationId;
  doc["user"] = currentUserId;

  JsonArray files = doc.createNestedArray("files");
  JsonObject file = files.createNestedObject();
  file["type"] = "image";
  file["transfer_method"] = "remote_url";
  file["url"] = "https:

  String jsonString;
  serializeJson(doc, jsonString);

  #ifdef NODEMCU_DEBUG
    Serial.println("API呼び出し中... (最大30秒待機)");
    Serial.println("Query: " + query);
    Serial.println("User ID: " + currentUserId);
    Serial.println("Conversation ID: " + (currentConversationId.length() > 0 ? currentConversationId : "(空)"));


    Serial.println("=== リクエスト送信前 ===");
    Serial.println("URL: " + String(apiUrl));
    Serial.println("JSON: " + jsonString);
    Serial.println("Free Heap: " + String(ESP.getFreeHeap()));
  #endif









  char thinkingPulse[] = "BUSY";
  writetoGB(thinkingPulse);


  int httpResponseCode = http.POST(jsonString);

  #ifdef NODEMCU_DEBUG
    Serial.println("=== リクエスト送信後 ===");
    Serial.println("Response Code: " + String(httpResponseCode));
  #endif

  if (httpResponseCode > 0) {
    String response = http.getString();
    #ifdef NODEMCU_DEBUG
      Serial.println("レスポンスコード: " + String(httpResponseCode));
    #endif


    if (httpResponseCode == 404) {
      #ifdef NODEMCU_DEBUG
        Serial.println("=== 404エラー詳細情報 ===");
        Serial.println("生レスポンス: " + response);
        Serial.println("リクエストURL: " + String(apiUrl));
        Serial.println("送信JSON: " + jsonString);
        Serial.println("========================");
      #endif
      http.end();
      return;
    }


    DynamicJsonDocument responseDoc(2048);
    DeserializationError error = deserializeJson(responseDoc, response);

    if (!error) {

      String answer = responseDoc["answer"].as<String>();
      #ifdef NODEMCU_DEBUG
        Serial.println("Answer: " + answer);
      #endif


      if (isFirstCall) {
        if (answer.length() > 0) {
          saveUserId(answer);
        }
      } else if (isSecondCall && isUsernameAuth) {

        String conversationId = "";
        if (responseDoc.containsKey("conversation_id")) {
          conversationId = responseDoc["conversation_id"].as<String>();
        }





        String expectedLanguage = "";
        String expectedUsername = "";


        int langIndex = query.indexOf("##language:");
        if (langIndex != -1) {
          int langStart = langIndex + 11;
          int langEnd = query.indexOf("\n", langStart);
          if (langEnd != -1) {
            expectedLanguage = query.substring(langStart, langEnd);
          } else {
            expectedLanguage = query.substring(langStart);
          }
          expectedLanguage.trim();
        }


        int userIndex = query.indexOf("##username:");
        if (userIndex != -1) {
          int userStart = userIndex + 11;
          int userEnd = query.indexOf("\n", userStart);
          if (userEnd != -1) {
            expectedUsername = query.substring(userStart, userEnd);
          } else {
            expectedUsername = query.substring(userStart);
          }
          expectedUsername.trim();
        }


        String responseLanguage = "";
        String responseUsername = "";

        int newlineIndex = answer.indexOf("\n");
        if (newlineIndex != -1) {
          responseLanguage = answer.substring(0, newlineIndex);
          responseUsername = answer.substring(newlineIndex + 1);
          responseLanguage.trim();
          responseUsername.trim();
        } else {

          responseUsername = answer;
          responseUsername.trim();
        }

        #ifdef NODEMCU_DEBUG
          Serial.println("=== 認証比較デバッグ ===");
          Serial.println("期待される言語: '" + expectedLanguage + "'");
          Serial.println("レスポンスの言語: '" + responseLanguage + "'");
          Serial.println("期待されるユーザー名: '" + expectedUsername + "'");
          Serial.println("レスポンスのユーザー名: '" + responseUsername + "'");
        #endif


        bool languageMatches = (expectedLanguage.length() == 0 || responseLanguage == expectedLanguage);
        bool usernameMatches = (expectedUsername.length() > 0 && responseUsername == expectedUsername);

        #ifdef NODEMCU_DEBUG
          Serial.println("言語一致: " + String(languageMatches ? "YES" : "NO"));
          Serial.println("ユーザー名一致: " + String(usernameMatches ? "YES" : "NO"));
        #endif

        if (languageMatches && usernameMatches) {

          if (conversationId.length() > 0) {
            saveConversationId(conversationId);
          }
          bool saveSuccess = saveUsername(expectedUsername);

          if (isUsernameAuth) {

            #ifndef NODEMCU_DEBUG
              if (saveSuccess) {
                char successMsg[4] = {'E', 9, 1, 0};
                writetoGB(successMsg);

                memcpy(lastNameAuthResponse, successMsg, sizeof(successMsg));
                hasNameAuthResponse = true;
              } else {
                char errorMsg[4] = {'E', 9, 2, 0};
                writetoGB(errorMsg);

                memcpy(lastNameAuthResponse, errorMsg, sizeof(errorMsg));
                hasNameAuthResponse = true;
              }
            #endif
          }

          #ifdef NODEMCU_DEBUG
            Serial.println("認証成功: usernameを保存しました");
            Serial.println("保存内容: " + expectedUsername);
            if (isUsernameAuth) {
              Serial.println("Game Boyに成功を通知しました");
            }
          #endif
        } else {

          if (isUsernameAuth) {
            #ifndef NODEMCU_DEBUG
              char errorMsg[4] = {'E', 9, 2, 0};
              writetoGB(errorMsg);

              memcpy(lastNameAuthResponse, errorMsg, sizeof(errorMsg));
              hasNameAuthResponse = true;
            #endif
          }



          if (conversationId.length() > 0 && currentConversationId.length() == 0) {
            saveConversationId(conversationId);
          }

          #ifdef NODEMCU_DEBUG
            Serial.println("認証失敗: 期待値と一致しませんでした");
            if (!languageMatches) {
              Serial.println("言語が一致しません");
            }
            if (!usernameMatches) {
              Serial.println("ユーザー名が一致しません");
            }
            if (isUsernameAuth) {
              Serial.println("Game Boyに失敗を通知しました");
            }
          #endif
        }
      } else {

        String queryToSave = query;
        int memInfoDelim = query.lastIndexOf("##");
        if (memInfoDelim != -1) {
          queryToSave = query.substring(0, memInfoDelim);
        }
        saveMessage(queryToSave);


        if (currentConversationId.length() == 0 && responseDoc.containsKey("conversation_id")) {
          String newConvId = responseDoc["conversation_id"].as<String>();
          if (newConvId.length() > 0) {
            saveConversationId(newConvId);
          }
        }


        String answerToSave = answer;
        int firstDelim = answer.indexOf("##");
        if (firstDelim != -1) {
          int secondDelim = answer.indexOf("##", firstDelim + 2);
          if (secondDelim != -1) {

            answerToSave = answer.substring(0, secondDelim);
          }
        }
        saveMessage(answerToSave);


        #ifndef NODEMCU_DEBUG
          if (answer.length() > 0) {

            uint8_t *buf = (uint8_t*)malloc(1024);
            uint8_t *buff = (uint8_t*)malloc(1024);

            if (buf == NULL || buff == NULL) {

              if (buf) free(buf);
              if (buff) free(buff);
              #ifdef NODEMCU_DEBUG
                Serial.println("メモリ割り当て失敗");
              #endif
              http.end();
              return;
            }


            uint8_t *ans = parseJPto1byte(buf, answer.c_str());
            uint8_t *ans7bit = wrapdataTo7bit(buff, ans);

            int textLength = strlen((char*)ans7bit);
            int maxChunkSize = 120;

            char c[128];
            int pos = 0;
            bool isDataSent = false;





            handleDataFromGameBoy();
            serial_ini();


            while(pos < textLength) {

              int chunkSize = (textLength - pos) > maxChunkSize ? maxChunkSize : (textLength - pos);

              c[0] = 'T';
              c[1] = API;
              c[2] = SUCCESS;
              c[3] = (char)signal_classification(WiFi.RSSI());

              int i = 4;
              for(int j = 0; j < chunkSize && i < 127; j++) {
                c[i++] = ans7bit[pos++];
              }
              c[i] = '\0';

              writetoGB(c);


              delay(25);
              while(!isDataSent) {
                yield();
                handleDataFromGameBoy();
                if(serialbuffer[0] != 0) {
                  if(serialbuffer[0]=='T' && serialbuffer[1]=='S' &&
                     serialbuffer[2]=='U' && serialbuffer[3]=='C') {
                    memset(c, 0, 128);
                    isDataSent = true;
                  } else if(serialbuffer[0]=='T' && serialbuffer[1]=='F' &&
                           serialbuffer[2]=='A' && serialbuffer[3]=='I' && serialbuffer[4]=='L') {
                    writetoGB(c);
                    delay(25);
                  } else if(serialbuffer[0]=='S' && serialbuffer[1]=='Y' &&
                           serialbuffer[2]=='N' && serialbuffer[3]=='C') {
                    resetEspSeqNo();
                    writetoGB(c);
                    delay(25);
                  }
                  serial_ini();
                }
              }
              isDataSent = false;
            }


            String endSignal = "TEND";
            writetoGB(endSignal);


            extern bool hasApiResponse;
            hasApiResponse = true;


            free(buf);
            free(buff);
          }
        #endif
      }
    } else {
      #ifdef NODEMCU_DEBUG
        Serial.println("JSONパースエラー: " + String(error.c_str()));
        Serial.println("生レスポンス: " + response);
      #endif
    }
  } else {
    #ifdef NODEMCU_DEBUG
      Serial.println("HTTPエラー: " + String(httpResponseCode));
      Serial.println("=== エラー詳細 ===");
      Serial.println("WiFi Status: " + String(WiFi.status()));
      Serial.println("Free Heap: " + String(ESP.getFreeHeap()));
      Serial.println("Client Connected: " + String(client.connected()));

      if (httpResponseCode == -1) {
        Serial.println("接続エラー: HTTPSサーバーへの接続に失敗しました");
        Serial.println("原因候補:");
        Serial.println("- DNS解決失敗");
        Serial.println("- SSL/TLS接続失敗");
        Serial.println("- メモリ不足");
        Serial.println("- ファイアウォール");
      } else if (httpResponseCode == -11) {
        Serial.println("タイムアウトエラー: API応答が遅すぎます");
        Serial.println("ネットワーク環境を確認するか、より長いタイムアウト時間を設定してください");
      }
    #endif
  }

  http.end();
}




void displayAnswerByNumber(int number) {
  #ifdef NODEMCU_DEBUG
    String answer = getAnswerByNumber(number);
    if (answer.startsWith("エラー")) {
      int count = getMessageCount();
      Serial.println("エラー: 無効な番号です。1から " + String(count) + " の範囲で指定してください。");
      return;
    }
    Serial.println("=== Answer #" + String(number) + " ===");
    Serial.println(answer);
  #endif
}



String getAnswerByNumber(int number) {
  if (number < 1) return "エラー: 無効な番号です。";
  if (!LittleFS.exists(ANSWERS_FILE)) return "エラー: 無効な番号です。";

  File file = LittleFS.open(ANSWERS_FILE, "r");
  if (!file) return "エラー: 無効な番号です。";

  int current = 0;
  while (file.available() >= (int)sizeof(uint16_t)) {
    uint16_t len;
    if (file.read((uint8_t*)&len, sizeof(len)) != sizeof(len)) break;

    current++;
    if (current == number) {
      if (len == 0) {
        file.close();
        return "";
      }
      char* buf = (char*)malloc(len + 1);
      if (!buf) {
        file.close();
        return "エラー: メモリ不足です。";
      }
      size_t bytesRead = file.readBytes(buf, len);
      buf[bytesRead] = '\0';
      String result = String(buf);
      free(buf);
      file.close();
      return result;
    } else {
      file.seek(file.position() + len);
    }
  }

  file.close();
  return "エラー: 無効な番号です。";
}


void connectToWiFi(String ssid, String pass) {
  #ifdef NODEMCU_DEBUG
    Serial.print("Wi-Fi接続中...");
    Serial.println("SSID: " + ssid);
  #endif

  WiFi.begin(ssid.c_str(), pass.c_str());
  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 30) {
    delay(500);
    #ifdef NODEMCU_DEBUG
      Serial.print(".");
    #endif
    retry++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    #ifdef NODEMCU_DEBUG
      Serial.println("\n接続成功: " + WiFi.localIP().toString());
    #endif


    File file = LittleFS.open(WIFI_FILE, "w");
    file.print(ssid + "," + pass + "\n");
    file.close();
    #ifdef NODEMCU_DEBUG
      Serial.println("Wi-Fi情報をLittleFSに保存しました");
    #endif
  } else {
    #ifdef NODEMCU_DEBUG
      Serial.println("\n接続失敗");
    #endif
  }
}


void displayWiFiInfo() {
  #ifdef NODEMCU_DEBUG
    Serial.println("=== Wi-Fi情報 ===");

    if (LittleFS.exists(WIFI_FILE)) {
      File file = LittleFS.open(WIFI_FILE, "r");
      String saved_ssid = file.readStringUntil(',');
      String saved_pass = file.readStringUntil('\n');
      file.close();
      saved_ssid.trim();
      saved_pass.trim();

      Serial.println("保存されたSSID: " + saved_ssid);
      Serial.println("保存されたパスワード: " + saved_pass);
    } else {
      Serial.println("Wi-Fi設定ファイルが見つかりません");
    }


    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("現在の接続状態: 接続済み");
      Serial.println("現在のSSID: " + WiFi.SSID());
      Serial.println("IP: " + WiFi.localIP().toString());
    } else {
      Serial.println("現在の接続状態: 未接続");
    }
  #endif
}


void displayIdFile() {
  #ifdef NODEMCU_DEBUG
    Serial.println("=== id.json の中身 ===");

    if (LittleFS.exists(ID_FILE)) {
      File file = LittleFS.open(ID_FILE, "r");
      if (file) {
        DynamicJsonDocument doc(256);
        DeserializationError error = deserializeJson(doc, file);
        file.close();

        if (!error) {
          String userId = doc["user_id"].as<String>();
          String conversationId = doc["conversation_id"].as<String>();
          String username = doc["username"].as<String>();

          Serial.println("User ID: " + userId);
          Serial.println("Conversation ID: " + conversationId);
          Serial.println("Username: " + (username.length() > 0 ? username : "(未設定)"));
        } else {
          Serial.println("JSONパースエラー: " + String(error.c_str()));
        }
      } else {
        Serial.println("ファイルを開けませんでした");
      }
    } else {
      Serial.println("id.jsonが見つかりません");
    }
  #endif
}


String getSignalQuality(int rssi) {
  if (rssi >= -70) {
    return "優良";
  } else if (rssi >= -80) {
    return "良好";
  } else if (rssi >= -90) {
    return "普通";
  } else {
    return "弱い";
  }
}


void displaySignalStrength() {
  #ifdef NODEMCU_DEBUG
    Serial.println("=== WiFi信号強度情報 ===");

    if (WiFi.status() == WL_CONNECTED) {
      int rssi = WiFi.RSSI();
      String quality = getSignalQuality(rssi);

      Serial.println("SSID: " + WiFi.SSID());
      Serial.println("信号強度: " + String(rssi) + " dBm");
      Serial.println("品質: " + quality);
      Serial.println("BSSID: " + WiFi.BSSIDstr());
      Serial.println("チャンネル: " + String(WiFi.channel()));


      Serial.println("\n--- 信号強度の目安 ---");
      Serial.println("-70 dBm以上: 優良（近い）");
      Serial.println("-80 dBm以上: 良好（標準的）");
      Serial.println("-90 dBm以上: 普通（やや遠い）");
      Serial.println("-90 dBm未満: 弱い（遠い）");
    } else {
      Serial.println("WiFiに接続されていません");
    }
  #endif
}


void clearGameData() {
  #ifdef NODEMCU_DEBUG
    Serial.println("=== ゲームデータクリア開始 ===");
  #endif


  if (LittleFS.exists(ID_FILE)) {
    String userId = getUserId();
    DynamicJsonDocument doc(256);
    doc["user_id"] = userId;
    doc["conversation_id"] = "";
    doc["username"] = "";

    File file = LittleFS.open(ID_FILE, "w");
    if (file) {
      serializeJson(doc, file);
      file.close();
      #ifdef NODEMCU_DEBUG
        Serial.println("id.json を初期化しました（userIDは維持: " + userId + "）");
      #endif
    }
  }


  if (LittleFS.exists(ANSWERS_FILE)) {
    LittleFS.remove(ANSWERS_FILE);
    #ifdef NODEMCU_DEBUG
      Serial.println("answers.json を削除しました");
    #endif
  }


  if (LittleFS.exists(MEMORY_STATUS_FILE)) {
    LittleFS.remove(MEMORY_STATUS_FILE);
    #ifdef NODEMCU_DEBUG
      Serial.println("memory_status.json を削除しました");
    #endif
  }

  #ifdef NODEMCU_DEBUG
    Serial.println("=== ゲームデータクリア完了 ===");
  #endif
}


void clearAllDataFiles() {
  #ifdef NODEMCU_DEBUG
    Serial.println("=== 起動時ファイルクリア開始 ===");
  #endif


  if (LittleFS.exists(ID_FILE)) {
    String userId = getUserId();
    DynamicJsonDocument doc(256);
    doc["user_id"] = userId;
    doc["conversation_id"] = "";
    doc["username"] = "";

    File file = LittleFS.open(ID_FILE, "w");
    if (file) {
      serializeJson(doc, file);
      file.close();
      #ifdef NODEMCU_DEBUG
        Serial.println("id.json を初期化しました（userIDは維持: " + userId + "）");
      #endif
    }
  }


  if (LittleFS.exists(ANSWERS_FILE)) {
    LittleFS.remove(ANSWERS_FILE);
    #ifdef NODEMCU_DEBUG
      Serial.println("answers.json を削除しました");
    #endif
  }


  if (LittleFS.exists(WIFI_FILE)) {
    if (LittleFS.remove(WIFI_FILE)) {
      #ifdef NODEMCU_DEBUG
        Serial.println("wifi.txt を削除しました");
      #endif
    }
  }


  if (LittleFS.exists(MEMORY_STATUS_FILE)) {
    LittleFS.remove(MEMORY_STATUS_FILE);
    #ifdef NODEMCU_DEBUG
      Serial.println("memory_status.json を削除しました");
    #endif
  }

  #ifdef NODEMCU_DEBUG
    Serial.println("=== 起動時ファイルクリア完了 ===");
  #endif
}




void loadMemoryStatus(int &maxIdx_Player, int &maxIdx_Emi, int &maxIdx_Toru, int &maxIdx_Saki, int &maxIdx_Koji) {

  maxIdx_Player = 4;
  maxIdx_Emi = 11;
  maxIdx_Toru = 18;
  maxIdx_Saki = 25;
  maxIdx_Koji = 32;

  if (LittleFS.exists(MEMORY_STATUS_FILE)) {
    File file = LittleFS.open(MEMORY_STATUS_FILE, "r");
    if (file) {
      DynamicJsonDocument doc(256);
      DeserializationError error = deserializeJson(doc, file);
      file.close();

      if (!error) {
        if (doc.containsKey("player")) maxIdx_Player = doc["player"].as<int>();
        if (doc.containsKey("emi")) maxIdx_Emi = doc["emi"].as<int>();
        if (doc.containsKey("toru")) maxIdx_Toru = doc["toru"].as<int>();
        if (doc.containsKey("saki")) maxIdx_Saki = doc["saki"].as<int>();
        if (doc.containsKey("koji")) maxIdx_Koji = doc["koji"].as<int>();


        #ifdef NODEMCU_DEBUG
          Serial.println("記憶解放状況を読み込みました");
          Serial.println("Player: " + String(maxIdx_Player) + ", Emi: " + String(maxIdx_Emi) +
                        ", Toru: " + String(maxIdx_Toru) + ", Saki: " + String(maxIdx_Saki) +
                        ", Koji: " + String(maxIdx_Koji));
        #endif
      }
    }
  }
}


void saveMemoryStatus(int maxIdx_Player, int maxIdx_Emi, int maxIdx_Toru, int maxIdx_Saki, int maxIdx_Koji) {
  DynamicJsonDocument doc(256);
  doc["player"] = maxIdx_Player;
  doc["emi"] = maxIdx_Emi;
  doc["toru"] = maxIdx_Toru;
  doc["saki"] = maxIdx_Saki;
  doc["koji"] = maxIdx_Koji;


  File file = LittleFS.open(MEMORY_STATUS_FILE, "w");
  if (file) {
    serializeJson(doc, file);
    file.close();
    #ifdef NODEMCU_DEBUG
      Serial.println("記憶解放状況を保存しました");
    #endif
  } else {
    #ifdef NODEMCU_DEBUG
      Serial.println("記憶解放状況の保存に失敗しました");
    #endif
  }
}


void updateAndSaveMemoryStatus(int idx, int &maxIdx_Player, int &maxIdx_Emi, int &maxIdx_Toru, int &maxIdx_Saki, int &maxIdx_Koji) {
  bool updated = false;

  if (idx >= 5 && idx <= 11) {
    if (idx > maxIdx_Player) { maxIdx_Player = idx; updated = true; }
  } else if (idx >= 12 && idx <= 18) {
    if (idx > maxIdx_Emi) { maxIdx_Emi = idx; updated = true; }
  } else if (idx >= 19 && idx <= 25) {
    if (idx > maxIdx_Toru) { maxIdx_Toru = idx; updated = true; }
  } else if (idx >= 26 && idx <= 32) {
    if (idx > maxIdx_Saki) { maxIdx_Saki = idx; updated = true; }
  } else if (idx >= 33 && idx <= 36) {
    if (idx > maxIdx_Koji) { maxIdx_Koji = idx; updated = true; }
  }

  if (updated) {
    saveMemoryStatus(maxIdx_Player, maxIdx_Emi, maxIdx_Toru, maxIdx_Saki, maxIdx_Koji);
  }
}




