#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>
#include <FS.h>
#include <LittleFS.h>
#include <WiFiClient.h>
#include <time.h>
#include "commwords.h"


#define WIFI_FILE "/wifi.txt"
#define ANSWERS_FILE "/answers.dat"
#define ID_FILE "/id.json"
#define MEMORY_STATUS_FILE "/memory_status.json"


const char* apiUrl = "https:
const char* apiToken = "Bearer YOUR_DIFY_API_TOKEN_HERE";


bool signalMode = false;


enum WiFiConnState { WIFI_CONN_IDLE, WIFI_CONN_CONNECTING, WIFI_CONN_DONE_SUCCESS, WIFI_CONN_DONE_FAILURE };
volatile WiFiConnState wifiConnState = WIFI_CONN_IDLE;
unsigned long wifiConnStartTime = 0;
const unsigned long WIFI_CONN_TIMEOUT_MS = 15000;


bool wifiReconnecting = false;
unsigned long wifiReconnStartTime = 0;
const unsigned long WIFI_RECONN_TIMEOUT_MS = 15000;


enum ApiCallState { API_CALL_IDLE, API_CALL_CALLING, API_CALL_DONE_SUCCESS, API_CALL_DONE_FAILURE };
volatile ApiCallState apiCallState = API_CALL_IDLE;
unsigned long apiCallStartTime = 0;
const unsigned long API_CALL_TIMEOUT_MS = 30000;





char esp_rx_buf[512];
volatile int esp_rx_buf_idx = 0;


char serialbuffer[256];
int serialIndex   = 0;





char lastApiResponse[128];
bool hasApiResponse = false;
bool isProcessingAPI = false;


char lastNameAuthResponse[128];
bool hasNameAuthResponse = false;


String lastSavedFixedText = "";


int maxIdx_Player = 4;
int maxIdx_Emi = 11;
int maxIdx_Toru = 18;
int maxIdx_Saki = 25;
int maxIdx_Koji = 32;




String getUserId();
String getConversationId();
String getUsername();
bool saveUserId(String userId);
bool saveConversationId(String conversationId);
bool saveUsername(String username);
void saveMessage(String message);
int getMessageCount();
String getAnswerByNumber(int number);
void callDifyAPI(String query);
void callDifyAPI(String query, bool isUsernameAuth);
void displaySavedMessages();
void displayAnswerByNumber(int number);
void connectToWiFi(String ssid, String pass);
void extractSSIDPassword(char* source);
void displayWiFiInfo();
void displayIdFile();
String getSignalQuality(int rssi);
void displaySignalStrength();
void clearAllDataFiles();
void loadMemoryStatus(int &maxIdx_Player, int &maxIdx_Emi, int &maxIdx_Toru, int &maxIdx_Saki, int &maxIdx_Koji);
void saveMemoryStatus(int maxIdx_Player, int maxIdx_Emi, int maxIdx_Toru, int maxIdx_Saki, int maxIdx_Koji);
void updateAndSaveMemoryStatus(int idx, int &maxIdx_Player, int &maxIdx_Emi, int &maxIdx_Toru, int &maxIdx_Saki, int &maxIdx_Koji);



uint8_t* wrapdataTo7bit(uint8_t* buf, uint8_t* str);
uint8_t* wrapTileDataTo7bit(uint8_t* buf, uint8_t* data, int size);
uint8_t getTileDataChunkSize(uint8_t* str);
uint8_t* wrapTileDataTo8bit(uint8_t* buf, uint8_t* str);
String codeToUTF8(uint8_t* code);


void dataSizeListIni();
int getTextDumpSize();
const char* loadTextdump(int idx);
int getDataDumpSize(char dtype);
int getTileDataDumpSize();
int getMapDataDumpSize();
int getMusicDataDumpSize();
int getDataSize(char dtype, char idx);
int getTileDataSize(char idx);
int getMapDataSize(char idx);
int getMusicDataSize(char idx);
const uint8_t* loadDatadump(char dtype, char idx);
const uint8_t* loadTileDatadump(char idx);
const uint8_t* loadMapDatadump(char idx);
const uint8_t* loadMusicDatadump(char idx);


void updateMemoryStatus(int idx) {
  updateAndSaveMemoryStatus(idx, maxIdx_Player, maxIdx_Emi, maxIdx_Toru, maxIdx_Saki, maxIdx_Koji);
}

struct ssids {
  String id;
  int rssi;
};

struct ssids mySsids[30];
char ssid[32];
char password[32];
int signal_strength;
boolean isFirsttime;


const uint16_t dataMask = 0xf00f;
const byte pinEspRd = 4;
const uint16_t pinEspRdMask = 1 << pinEspRd;
const byte pinEspClk = 5;
const uint16_t pinEspClkMask = 1 << pinEspClk;
byte pinLED = 16;

char outbuffer[256];
volatile int outindex;
volatile bool outFilled = false;
char inbuffer[256];
volatile int inindex;
volatile bool inFilled = false;







int pivot(int i, int j) {
    int k = i + 1;
    while (k <= j && mySsids[i].rssi == mySsids[k].rssi) k++;
    if (k > j) return -1;
    if (mySsids[i].rssi >= mySsids[k].rssi) return i;
    return k;
}
int partition(int i, int j, int x) {
    int l = i, r = j;
    while (l <= r) {
        while (l <= j && mySsids[l].rssi < x)  l++;
        while (r >= i && mySsids[r].rssi >= x) r--;
        if (l > r) break;
        String s = mySsids[l].id;
        int rs = mySsids[l].rssi;
        mySsids[l].id = mySsids[r].id;
        mySsids[l].rssi = mySsids[r].rssi;
        mySsids[r].id = s;
        mySsids[r].rssi = rs;
        l++; r--;
    }
    return l;
}
void quickSort(int i, int j) {
    if (i == j) return;
    int p = pivot(i, j);
    if (p != -1) {
        int k = partition(i, j, mySsids[p].rssi);
        quickSort(i, k - 1);
        quickSort(k, j);
    }
}
void sort(int num_data) {
    quickSort(0, num_data - 1);
}
/
String textExtractor(char s[]){
  int i=0;
  String tex;
  while(s[i]!='\0'){
    tex+=s[i];
    i++;
  }
  return tex;
}

void SSIDlookup(){
  #ifdef NODEMCU_DEBUG

    Serial.println("利用可能なWi-Fiネットワークをスキャン中...");
    int networkCount = WiFi.scanNetworks();

    if (networkCount == 0) {
      Serial.println("利用可能なネットワークが見つかりませんでした。");
      return;
    }


    Serial.println("\n利用可能なネットワーク:");
    for (int i = 0; i < networkCount; ++i) {
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (信号強度: ");
      Serial.print(WiFi.RSSI(i));
      Serial.println(" dBm)");
    }


    Serial.println("\n接続するネットワークの番号を入力してください（Enterキーで確定）:");
    while (!Serial.available()) {
      delay(100);
    }
    String input = Serial.readStringUntil('\n');
    input.trim();
    int selectedNetwork = input.toInt();

    if (selectedNetwork < 1 || selectedNetwork > networkCount) {
      Serial.println("無効な選択です。");
      return;
    }


    Serial.println("パスワードを入力してください（Enterキーで確定）:");
    while (!Serial.available()) {
      delay(100);
    }
    String passwordInput = Serial.readStringUntil('\n');
    passwordInput.trim();


    strcpy(ssid, WiFi.SSID(selectedNetwork - 1).c_str());
    strcpy(password, passwordInput.c_str());

    Serial.print("選択したSSID: ");
    Serial.println(ssid);
    Serial.println("パスワードを設定しました。");


    connectToWiFiFromSerial();
  #else

    serial_ini();


    String SendSSID = "S";


    int networkCount = WiFi.scanNetworks();


    if (networkCount == 0) {

      uint8_t errorBuf[128];
      uint8_t error7bitBuf[256];
      uint8_t *encodedError = parseJPto1byte(errorBuf, "NO NETWORKS FOUND");
      uint8_t *safeError = wrapdataTo7bit(error7bitBuf, encodedError);
      SendSSID += (char*)safeError;
      SendSSID += "\n";
    } else {

      for (int i = 0; i < networkCount; ++i) {
        if(i < 30){
          mySsids[i].id = WiFi.SSID(i);
          mySsids[i].rssi = WiFi.RSSI(i);
        }
      }




      sort(networkCount);



      uint8_t ssidBuf[128];
      uint8_t ssid7bitBuf[256];
      for(int i = networkCount-1; i > networkCount-11; i--){
        if(i >= 0){
          uint8_t *encodedSSID = parseJPto1byte(ssidBuf, mySsids[i].id.c_str());
          uint8_t *safeSSID = wrapdataTo7bit(ssid7bitBuf, encodedSSID);
          SendSSID += (char*)safeSSID;
          SendSSID += "\n";
        }
      }


      int Slen = SendSSID.length() + 1;
      char SSSID[Slen];
      SendSSID.toCharArray(SSSID, Slen);
      writetoGB(SSSID);
    }

    handleDataFromGameBoy();

  #endif
}


void connectToWiFiFromSerial(){
  #ifdef NODEMCU_DEBUG

    Serial.println("Wi-Fiに接続中...");


    if (serialbuffer[0] == 'S' && serialbuffer[1] == 'P' &&
        serialbuffer[2] == 'A' && serialbuffer[3] == 'S') {
      extractSSIDPassword(serialbuffer);
    }


    String ssidStr = String(ssid);
    String passStr = String(password);
    connectToWiFi(ssidStr, passStr);

  #else

    extractSSIDPassword(serialbuffer);


    char debugMsg[128] = {'E', DEBUG, 0};
    strcat(debugMsg, "WiFi Start: ");
    strcat(debugMsg, ssid);
    writetoGB(debugMsg);


    String ssidStr = String(ssid);
    String passStr = String(password);
    connectToWiFi(ssidStr, passStr);


    if (WiFi.status() == WL_CONNECTED) {

      String currentUserId = getUserId();
      if (currentUserId == "newuser") {


        while (getUserId() == "newuser") {
          callDifyAPI("newuser");
          delay(1000);
        }
      }

      char s[4] = {'E', WIFI, SUCCESS, (char)signal_classification(WiFi.RSSI())};
      writetoGB(s);

    } else {
      char s2[3] = {'E', WIFI, FAILURE};
      writetoGB(s2);

      pass_ini();
    }
  #endif
}


void extractSSIDPassword(char* source) {
  bool isPass = false;
  int i = 0;
  int sourceIndex = 4;

  ssid_ini();
  pass_ini();

  while(source[sourceIndex] != '\0') {
    if(source[sourceIndex] == '\n') {
      isPass = true;
      ssid[i] = '\0';
      i = 0;
      sourceIndex++;
      continue;
    }

    if(!isPass) {
      ssid[i] = source[sourceIndex];
    } else {
      password[i] = source[sourceIndex];
    }
    i++;
    sourceIndex++;
  }

  password[i] = '\0';


  uint8_t* ssidBytes = (uint8_t*)ssid;
  String utf8SSID = codeToUTF8(ssidBytes);
  utf8SSID.toCharArray(ssid, sizeof(ssid));


  uint8_t* passwordBytes = (uint8_t*)password;
  String asciiPassword = codeToUTF8(passwordBytes);
  asciiPassword.toCharArray(password, sizeof(password));


  char infoMsg[64];
  snprintf(infoMsg, sizeof(infoMsg), "i got %s,%s", ssid, password);
  writetoGB(infoMsg);
}

void loop() {
  #ifdef NODEMCU_DEBUG

    if (Serial.available() > 0) {
      String input = Serial.readStringUntil('\n');
      Serial.print("受信したデータ: ");
      Serial.println(input);


      serialIndex = 0;
      while (serialIndex < input.length() && serialIndex < 128) {
        serialbuffer[serialIndex] = input.charAt(serialIndex);
        serialIndex++;
      }
      serialbuffer[serialIndex] = '\0';


      Serial.print("serialbufferに転送: ");
      Serial.println(serialbuffer);
      Serial.print("serialIndex: ");
      Serial.println(serialIndex);


      input.trim();
      if (input.startsWith("show ")) {

        int number = input.substring(5).toInt();
        displayAnswerByNumber(number);
      } else if (input == "list") {

        displaySavedMessages();
      } else if (input.startsWith("api ")) {

        String query = input.substring(4);
        query.trim();
        if (query.length() > 0) {
          callDifyAPI(query);
        } else {
          Serial.println("使用方法: api [メッセージ]");
        }
      } else if (input.startsWith("wifi ")) {

        String params = input.substring(5);
        params.trim();

        int spaceIndex = params.indexOf(' ');
        if (spaceIndex > 0) {
          String ssidStr = params.substring(0, spaceIndex);
          String passStr = params.substring(spaceIndex + 1);
          ssidStr.trim();
          passStr.trim();

          if (ssidStr.length() > 0 && passStr.length() > 0) {
            connectToWiFi(ssidStr, passStr);
          } else {
            Serial.println("使用方法: wifi [SSID] [パスワード]");
          }
        } else {
          Serial.println("使用方法: wifi [SSID] [パスワード]");
        }
      } else if (input == "id") {

        displayIdFile();
      } else if (input == "signal") {

        signalMode = true;
        Serial.println("=== signalモード開始 ===");
        Serial.println("リアルタイムでWiFi信号強度を表示します");
        Serial.println("'end'と入力してモードを終了してください");
        Serial.println("");
      } else if (input == "end") {

        if (signalMode) {
          signalMode = false;
          Serial.println("");
          Serial.println("=== signalモード終了 ===");
        } else {
          Serial.println("現在signalモードではありません");
        }
      } else if (input == "scan" || input == "ssid") {

        Serial.println("=== Wi-Fiネットワークスキャン ===");
        int networkCount = WiFi.scanNetworks();

        if (networkCount == 0) {
          Serial.println("利用可能なネットワークが見つかりませんでした。");
        } else {
          Serial.println("利用可能なネットワーク:");
          for (int i = 0; i < networkCount; ++i) {
            Serial.print(i + 1);
            Serial.print(": ");
            Serial.print(WiFi.SSID(i));
            Serial.print(" (信号強度: ");
            Serial.print(WiFi.RSSI(i));
            Serial.print(" dBm, ");
            Serial.print(getSignalQuality(WiFi.RSSI(i)));
            Serial.println(")");
          }
          Serial.println("総数: " + String(networkCount) + " ネットワーク");
        }
      } else if (input == "clear" || input == "reset") {

        Serial.println("=== ファイル初期化 ===");

        bool success = true;


        if (LittleFS.exists(ID_FILE)) {
          if (LittleFS.remove(ID_FILE)) {
            Serial.println("id.json を削除しました");
          } else {
            Serial.println("id.json の削除に失敗しました");
            success = false;
          }
        } else {
          Serial.println("id.json は存在しません");
        }


        if (LittleFS.exists(ANSWERS_FILE)) {
          if (LittleFS.remove(ANSWERS_FILE)) {
            Serial.println("answer.json を削除しました");
          } else {
            Serial.println("answer.json の削除に失敗しました");
            success = false;
          }
        } else {
          Serial.println("answer.json は存在しません");
        }


        if (LittleFS.exists(WIFI_FILE)) {
          if (LittleFS.remove(WIFI_FILE)) {
            Serial.println("wifi.txt を削除しました");
          } else {
            Serial.println("wifi.txt の削除に失敗しました");
            success = false;
          }
        } else {
          Serial.println("wifi.txt は存在しません");
        }


        if (LittleFS.exists(MEMORY_STATUS_FILE)) {
          if (LittleFS.remove(MEMORY_STATUS_FILE)) {
            Serial.println("memory_status.json を削除しました");

            maxIdx_Player = 4;
            maxIdx_Emi = 11;
            maxIdx_Toru = 18;
            maxIdx_Saki = 25;
            maxIdx_Koji = 32;
          } else {
            Serial.println("memory_status.json の削除に失敗しました");
            success = false;
          }
        } else {
          Serial.println("memory_status.json は存在しません");
        }

        if (success) {
          Serial.println("=== 初期化完了 ===");
          Serial.println("すべてのファイルが初期化されました");
        } else {
          Serial.println("=== 初期化中にエラーが発生しました ===");
        }
      } else if (input == "files" || input == "ls") {

        Serial.println("=== LittleFS ファイル一覧 ===");


        if (LittleFS.exists(ID_FILE)) {
          File file = LittleFS.open(ID_FILE, "r");
          Serial.print("id.json: ");
          Serial.print(file.size());
          Serial.println(" bytes");
          file.close();
        } else {
          Serial.println("id.json: 存在しません");
        }

        if (LittleFS.exists(ANSWERS_FILE)) {
          File file = LittleFS.open(ANSWERS_FILE, "r");
          Serial.print("answer.json: ");
          Serial.print(file.size());
          Serial.println(" bytes");
          file.close();
        } else {
          Serial.println("answer.json: 存在しません");
        }

        if (LittleFS.exists(WIFI_FILE)) {
          File file = LittleFS.open(WIFI_FILE, "r");
          Serial.print("wifi.txt: ");
          Serial.print(file.size());
          Serial.println(" bytes");
          file.close();
        } else {
          Serial.println("wifi.txt: 存在しません");
        }


        FSInfo fs_info;
        LittleFS.info(fs_info);
        Serial.println("--- ファイルシステム情報 ---");
        Serial.print("総容量: ");
        Serial.print(fs_info.totalBytes);
        Serial.println(" bytes");
        Serial.print("使用量: ");
        Serial.print(fs_info.usedBytes);
        Serial.println(" bytes");
                 Serial.print("空き容量: ");
         Serial.print(fs_info.totalBytes - fs_info.usedBytes);
         Serial.println(" bytes");
       } else if (input == "test" || input == "ping") {

         Serial.println("=== API接続テスト ===");

         if (WiFi.status() != WL_CONNECTED) {
           Serial.println("エラー: WiFiに接続されていません");
           Serial.println("まず 'wifi SSID password' でWiFiに接続してください");
           return;
         }

         Serial.println("WiFi接続: OK");
         Serial.println("IP: " + WiFi.localIP().toString());
         Serial.println("信号強度: " + String(WiFi.RSSI()) + " dBm");


         WiFiClientSecure client;
         client.setInsecure();

         Serial.println("API サーバーへの接続テスト中...");
         if (client.connect("dify.nanu.studio", 443)) {
           Serial.println("API サーバー接続: OK");
           client.stop();


           Serial.println("テスト用API呼び出し実行中...");
           callDifyAPI("test");
         } else {
           Serial.println("API サーバー接続: 失敗");
           Serial.println("- DNS解決の問題の可能性があります");
           Serial.println("- ファイアウォールの問題の可能性があります");
           Serial.println("- サーバーがダウンしている可能性があります");
         }
       }


      static unsigned long lastSignalDisplay = 0;
      if (signalMode && millis() - lastSignalDisplay > 1000) {
        lastSignalDisplay = millis();

        if (WiFi.status() == WL_CONNECTED) {
          int rssi = WiFi.RSSI();
          String quality = getSignalQuality(rssi);
          Serial.println("[SIGNAL] " + String(rssi) + " dBm (" + quality + ") - 'end'で終了");
        } else {
          Serial.println("[SIGNAL] WiFi未接続 - 'end'で終了");
        }
      }

      delay(100);
    }
  #else
    if(isFirsttime){

      isFirsttime=false;
    }

    handleDataFromGameBoy();
  #endif



    if(serialbuffer[0] !=0){
      char sigF[4]={serialbuffer[0],serialbuffer[1], serialbuffer[2],serialbuffer[3]};

      switch(sigF[0]){


        case 'S':
          if(sigF[1]=='S'&&sigF[2]=='I'&&sigF[3]=='D'){
            resetEspSeqNo();
            SSIDlookup();
          }
          else if(sigF[1]=='Y'&&sigF[2]=='N'&&sigF[3]=='C'){
            resetEspSeqNo();
            #ifdef NODEMCU_DEBUG
              Serial.println("SYNC received: SeqNo reset to 0");
            #endif
          }
          break;

        case 'G':
          if(sigF[1]=='D'&&sigF[2]=='A'&&sigF[3]=='T'){
            resetEspSeqNo();
            char dtype = serialbuffer[4];
            char idx = serialbuffer[5];
            sendDataToGB(dtype, idx);
          }
          else if(sigF[1]=='T'&&sigF[2]=='X'&&sigF[3]=='R'){
            resetEspSeqNo();


            uint16_t idx = (serialbuffer[4] & 0x7F) | (((uint16_t)(serialbuffer[5] & 0x7F)) << 7);


            if (idx != 999 && (idx == 0 || idx > getTextDumpSize())) {
              #ifdef NODEMCU_DEBUG
                Serial.print("Invalid GTXR index: ");
                Serial.println(idx);
              #endif
              serial_ini();
              break;
            }




            if (idx == 1) {
              clearAllDataFiles();
              #ifdef NODEMCU_DEBUG
                Serial.println("text_jp_0 request triggered data initialization");
              #endif
            }

            sendTextToGB(idx);
          }
          else if(sigF[1]=='M'&&sigF[2]=='T'&&sigF[3]=='A'){
            resetEspSeqNo();

            char hexIdx[5];
            memcpy(hexIdx, serialbuffer + 4, 4);
            hexIdx[4] = '\0';
            uint16_t idx = (uint16_t)strtol(hexIdx, NULL, 16);

            char hexChunks[3];
            memcpy(hexChunks, serialbuffer + 8, 2);
            hexChunks[2] = '\0';
            uint8_t chunks = (uint8_t)strtol(hexChunks, NULL, 16);

            sendStoryMetaToGB(idx, chunks);
          }
          else if(sigF[1]=='P'&&sigF[2]=='A'&&sigF[3]=='G'){
            resetEspSeqNo();

            char hexIdx[5];
            memcpy(hexIdx, serialbuffer + 4, 4);
            hexIdx[4] = '\0';
            uint16_t idx = (uint16_t)strtol(hexIdx, NULL, 16);

            char hexPage[3];
            memcpy(hexPage, serialbuffer + 8, 2);
            hexPage[2] = '\0';
            uint8_t page = (uint8_t)strtol(hexPage, NULL, 16);

            char hexChunks[3];
            memcpy(hexChunks, serialbuffer + 10, 2);
            hexChunks[2] = '\0';
            uint8_t chunks = (uint8_t)strtol(hexChunks, NULL, 16);

            sendPageToGB(idx, page, chunks);
          }
          break;

        case 'A':
          if(sigF[0]=='A'&&sigF[1]=='R'&&sigF[2]=='E'&&sigF[3]=='S'){
            resetEspSeqNo();
            #ifdef NODEMCU_DEBUG
              Serial.println("API結果再送要求");
            #endif

            if (hasApiResponse) {

              writetoGB(lastApiResponse);
              #ifdef NODEMCU_DEBUG
                Serial.println("保存されたAPIレスポンスを再送しました");
              #endif
            } else {
              #ifndef NODEMCU_DEBUG

                char errorMsg[20] = {'E', API, FAILURE, 0};
                strcat(errorMsg, "No Response");
                writetoGB(errorMsg);
              #endif
              #ifdef NODEMCU_DEBUG
                Serial.println("APIレスポンスがまだありません");
              #endif
            }
          }
          break;

        case 'T':
          if(sigF[0]=='T'&&sigF[1]=='A'&&sigF[2]=='L'&&sigF[3]=='K'){


            if (isProcessingAPI) {
              serial_ini();
              break;
            }
            isProcessingAPI = true;

            resetEspSeqNo();


            uint8_t* messageBytes = (uint8_t*)(serialbuffer + 4);
            String message;


            if (messageBytes[0] == '\0') {


              message = loadTextdump(510);
            } else if (memcmp(messageBytes, "vote", 4) == 0 && messageBytes[4] == '\0') {

              message = "vote";
            } else {

              message = codeToUTF8(messageBytes);
            }

            #ifdef NODEMCU_DEBUG
              Serial.println("AI会話開始: " + message);
            #else
              char debugMsg[128] = {'E', DEBUG, 0};
              strcat(debugMsg, "API Start: ");
              strcat(debugMsg, message.c_str());
              writetoGB(debugMsg);
            #endif


            hasApiResponse = false;
            memset(lastApiResponse, 0, sizeof(lastApiResponse));

            if (message.length() > 0) {




              int count_Player = (maxIdx_Player >= 5) ? (maxIdx_Player - 5 + 1) : 0;
              int count_Emi = (maxIdx_Emi >= 12) ? (maxIdx_Emi - 12 + 1) : 0;
              int count_Toru = (maxIdx_Toru >= 19) ? (maxIdx_Toru - 19 + 1) : 0;
              int count_Saki = (maxIdx_Saki >= 26) ? (maxIdx_Saki - 26 + 1) : 0;
              int count_Koji = (maxIdx_Koji >= 33) ? (maxIdx_Koji - 33 + 1) : 0;


              message += "##" + String(count_Player) + "," + String(count_Emi) + "," + String(count_Toru) + "," + String(count_Saki) + "," + String(count_Koji);

              #ifdef NODEMCU_DEBUG
                Serial.println("Memory Status Injected: " + message);
              #endif

              callDifyAPI(message);
            } else {
              #ifndef NODEMCU_DEBUG

                char errorMsg[20] = {'E', API, FAILURE, 0};
                strcat(errorMsg, "No Message");
                writetoGB(errorMsg);
              #endif
            }

            serial_ini();
            isProcessingAPI = false;
          }
          break;

        case 'W':
          if(sigF[0]=='W'&&sigF[1]=='I'&&sigF[2]=='F'&&sigF[3]=='I'){
            resetEspSeqNo();

            extractSSIDPassword(serialbuffer);

            #ifdef NODEMCU_DEBUG
              Serial.println("WiFi接続開始（ノンブロッキング）");
              Serial.println("SSID: " + String(ssid));
              Serial.println("Password: " + String(password));
            #endif


            WiFi.begin(ssid, password);
            wifiConnStartTime = millis();
            wifiConnState = WIFI_CONN_CONNECTING;





            #ifndef NODEMCU_DEBUG
              char startMsg[5] = {'W', 'A', 'I', 'T', 0};
              writetoGB(startMsg);
            #endif
          }
          else if(sigF[0]=='W'&&sigF[1]=='C'&&sigF[2]=='H'&&sigF[3]=='K'){
            #ifdef NODEMCU_DEBUG
              Serial.println("WiFi状態確認（WCHK）");
            #endif

            #ifndef NODEMCU_DEBUG
              if (wifiConnState == WIFI_CONN_CONNECTING) {

                char waitMsg[5] = {'W', 'A', 'I', 'T', 0};
                writetoGB(waitMsg);
              } else if (wifiConnState == WIFI_CONN_DONE_SUCCESS) {

                String ssidStr = String(ssid);
                String passStr = String(password);

                File file = LittleFS.open(WIFI_FILE, "w");
                file.print(ssidStr + "," + passStr + "\n");
                file.close();


                String currentUserId = getUserId();
                if (currentUserId == "newuser") {
                  callDifyAPI("newuser");
                }


                configTime(9 * 3600, 0, "ntp.nict.jp", "time.google.com");
                unsigned long ntpStart = millis();
                while (time(nullptr) < 100000UL && millis() - ntpStart < 3000) {
                  delay(100);
                }
                time_t now = time(nullptr);
                struct tm *ti = localtime(&now);
                uint8_t dateMonth = (now >= 100000UL) ? (uint8_t)(ti->tm_mon + 1) : 0;
                uint8_t dateDay   = (now >= 100000UL) ? (uint8_t)(ti->tm_mday)    : 0;

                char s[7] = {'E', WIFI, SUCCESS, (char)signal_classification(WiFi.RSSI()), (char)dateMonth, (char)dateDay, 0};
                writetoGB(s);
                wifiConnState = WIFI_CONN_IDLE;
              } else if (wifiConnState == WIFI_CONN_DONE_FAILURE) {

                char s2[4] = {'E', WIFI, FAILURE, 0};
                writetoGB(s2);
                wifiConnState = WIFI_CONN_IDLE;
                pass_ini();
              } else {


                if (WiFi.status() == WL_CONNECTED) {
                    time_t now = time(nullptr);
                    struct tm *ti = localtime(&now);
                    uint8_t dateMonth = (now >= 100000UL) ? (uint8_t)(ti->tm_mon + 1) : 0;
                    uint8_t dateDay   = (now >= 100000UL) ? (uint8_t)(ti->tm_mday)    : 0;
                    char s[7] = {'E', WIFI, SUCCESS, (char)signal_classification(WiFi.RSSI()), (char)dateMonth, (char)dateDay, 0};
                    writetoGB(s);
                } else {
                    char s2[4] = {'E', WIFI, FAILURE, 0};
                    writetoGB(s2);
                }
              }
            #endif
          }
          else if(sigF[0]=='W'&&sigF[1]=='R'&&sigF[2]=='E'&&sigF[3]=='S'){
            #ifdef NODEMCU_DEBUG
              Serial.println("WiFi結果再送要求");
            #endif

            #ifndef NODEMCU_DEBUG

              if (WiFi.status() == WL_CONNECTED) {
                time_t now = time(nullptr);
                struct tm *ti = localtime(&now);
                uint8_t dateMonth = (now >= 100000UL) ? (uint8_t)(ti->tm_mon + 1) : 0;
                uint8_t dateDay   = (now >= 100000UL) ? (uint8_t)(ti->tm_mday)    : 0;
                char s[7] = {'E', WIFI, SUCCESS, (char)signal_classification(WiFi.RSSI()), (char)dateMonth, (char)dateDay, 0};
                writetoGB(s);
              } else {
                char s2[4] = {'E', WIFI, FAILURE, 0};
                writetoGB(s2);
              }

              #ifdef NODEMCU_DEBUG
                Serial.println("WiFi接続結果を再送しました");
              #endif
            #endif
          }
          break;

        case 'L':
          if(sigF[1]=='A'&&sigF[2]=='N'&&sigF[3]=='G'){
            resetEspSeqNo();
            uint8_t lang = serialbuffer[4];
            setLanguage(lang);

            #ifdef NODEMCU_DEBUG
              Serial.print("Language setting received: ");
              Serial.println(lang);
            #endif





          }
          else if(sigF[1]=='I'&&sigF[2]=='S'&&sigF[3]=='T'){
            resetEspSeqNo();
            #ifdef NODEMCU_DEBUG
              Serial.println("answer.json一覧表示");
            #endif


            displaySavedMessages();

            #ifndef NODEMCU_DEBUG

              char successMsg[20] = {'E', API, SUCCESS, 0};
              strcat(successMsg, "List Complete");
              writetoGB(successMsg);
            #endif
          }
          break;

        case 'N':
          if(sigF[0]=='N'&&sigF[1]=='A'&&sigF[2]=='M'&&sigF[3]=='E'){
            resetEspSeqNo();

            uint8_t* usernameCode = (uint8_t*)(serialbuffer + 4);
            bool hasRawUsername = (usernameCode[0] != '\0');
            String username = codeToUTF8(usernameCode);

            #ifdef NODEMCU_DEBUG
              Serial.println("ユーザー名認証開始: " + username);
            #endif


            if (hasRawUsername) {

              String languageSetting = (getCurrentLanguage() == 0) ? "japanese" : "english";


              String apiQuery = "##language:" + languageSetting + "\n##username:" + username;

              #ifdef NODEMCU_DEBUG
                Serial.println("API Query: " + apiQuery);
              #endif


              if (WiFi.status() != WL_CONNECTED) {
                #ifndef NODEMCU_DEBUG
                  char errorMsg[4] = {'E', NAME, FAILURE, 0};
                  writetoGB(errorMsg);

                  memcpy(lastNameAuthResponse, errorMsg, sizeof(errorMsg));
                  hasNameAuthResponse = true;
                #endif
                #ifdef NODEMCU_DEBUG
                  Serial.println("ユーザー名認証失敗: WiFi未接続");
                #endif
                break;
              }


              callDifyAPI(apiQuery, true);

            } else {
              #ifndef NODEMCU_DEBUG

                char errorMsg[4] = {'E', NAME, FAILURE, 0};
                writetoGB(errorMsg);

                memcpy(lastNameAuthResponse, errorMsg, sizeof(errorMsg));
                hasNameAuthResponse = true;
              #endif

              #ifdef NODEMCU_DEBUG
                Serial.println("ユーザー名認証失敗: 空の名前");
              #endif
            }
          } else if(sigF[0]=='N'&&sigF[1]=='R'&&sigF[2]=='E'&&sigF[3]=='S'){
            #ifdef NODEMCU_DEBUG
              Serial.println("名前認証結果再送要求");
            #endif

            if (hasNameAuthResponse) {

              writetoGB(lastNameAuthResponse);
              #ifdef NODEMCU_DEBUG
                Serial.println("保存された名前認証結果を再送しました");
              #endif
            } else {
              #ifndef NODEMCU_DEBUG

                char errorMsg[20] = {'E', NAME, FAILURE, 0};
                strcat(errorMsg, "No Response");
                writetoGB(errorMsg);
              #endif
              #ifdef NODEMCU_DEBUG
                Serial.println("名前認証結果がまだありません");
              #endif
            }
          }
          break;



        default:
          break;
      }
      serial_ini();
    }


    if (wifiConnState == WIFI_CONN_CONNECTING) {
      if (WiFi.status() == WL_CONNECTED) {
        wifiConnState = WIFI_CONN_DONE_SUCCESS;
        #ifdef NODEMCU_DEBUG
          Serial.println("WiFi接続成功（ノンブロッキング）");
        #endif
      } else if (millis() - wifiConnStartTime > WIFI_CONN_TIMEOUT_MS) {
        wifiConnState = WIFI_CONN_DONE_FAILURE;
        WiFi.disconnect();
        #ifdef NODEMCU_DEBUG
          Serial.println("WiFi接続タイムアウト（ノンブロッキング）");
        #endif
      }
    }

    if(password[0]!='\0')maintainWifi();

    yield();

}




void __arduino_ide_separator() {

}
