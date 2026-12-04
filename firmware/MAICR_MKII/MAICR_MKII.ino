#include <Servo.h>
#include <Stepper.h>
#include <IRremote.h>

//赤外線用変数
const int ReceiverPin = 11;  // 赤外線受信モジュール接続ピンをD2に
IRrecv irrecv(ReceiverPin);  // IR受信オブジェクトの生成(使用ピンを指定)
decode_results results;      // 受信情報の格納先(メーカー名/受信したデータ&ビット数など)

//サーボ用変数
Servo servo_8;  //0:開く 50:閉める
bool servo = true;   //false
int sc = 0;  //0:通常　1:+ 2:-

//モーター用変数
const int IN1 = 4;
const int IN2 = 5;
const int IN3 = 6;
const int IN4 = 7;

//テンポ計測変数
int STemp;
int ETemp;
float tempo;
bool BTempo = true;

//ステッピングモーター変数
#define PIN1 A5  // 青 
#define PIN2 A4  // ピンク
#define PIN3 A3  // 黄
#define PIN4 A2  // オレンジ
#define STEP 2048
Stepper stepper1(STEP, PIN1, PIN3, PIN2, PIN4);  // オブジェクトを生成

//マイク用変数
int d8_data;    // digitalデータ用
int a0_data;    // analogデータ用
float v_data;// 電圧値変換用変数
bool mic = true;   //false

//ダンス変数
bool dance = false;   //false
long SMillis = 1000 ^ 5000;
long EMillis;
int i = 0;
//const int dancing[] {HIGH, LOW, LOW, HIGH, 50, 0, 2500, LOW, HIGH, HIGH, LOW, 0, 0, 2500, };  //IN1,IN2,IN3,IN4,servo8,step,delay
const int dancing[] {LOW, LOW, LOW, LOW, 0, -70, 500, LOW, LOW, LOW, LOW, 50, 70, 500};  //IN1,IN2,IN3,IN4,servo8,step,delay

//リセット変数
float whachDog;
const long WAIT = 60000;//1分

void setup() {
  // put your setup code here, to run once:
  pinMode(IN1, OUTPUT);   // デジタルピンを出力に設定
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stepper1.setSpeed( 15 );  // 1分間当たりの回転数を設定(rpm)
  pinMode(PIN1, OUTPUT);    // デジタルピンを出力に設定
  pinMode(PIN2, OUTPUT);
  pinMode(PIN3, OUTPUT);
  pinMode(PIN4, OUTPUT);

  pinMode(2, INPUT);


  servo_8.attach(8, 500, 2500);

  Serial.begin(115200);       // シリアルポートを初期化
  irrecv.enableIRIn();        // 赤外線(IR)受信モジュールを有効に
  servo_8.write(50);

  pinMode(9, INPUT);     // センサ情報入力設定

  delay(500);
  Serial.println("リモコンのキーを押して下さい！");

}

void(*resetFunc)(void) = 0;

void loop() {

  a0_data = analogRead(A0);   // アナログデータ
  d8_data = digitalRead(9);  // デジタルデータ
  v_data = (float)a0_data / 1024.0f * 5.0f;

  if (irrecv.decode(&results)) {           // 赤外線受信モジュールからデータを受信したかの確認

    whachDog = millis();
    
    if ( results.value == 0x81DB40BF ) {     // "2"が押された時
      Serial.println("2キーON");
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    }
    else if ( results.value == 0x81DB10EF ) { // "8"が押された時
      Serial.println("8キーON");
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    }
    else if ( results.value == 0x81DB20DF ) { // "4"が押された時
      Serial.println("4キーON");
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    }
    else if ( results.value == 0x81DB609F ) { // "6"が押された時
      Serial.println("6キーON");
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    }
    else if ( results.value == 0x81DBA05f ) { // "5"が押された時
      Serial.println("5キーON");
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
      sc = 0;
    }
    else if ( results.value == 0x81DBCE31 ) {
      Serial.print("11キーON");
      if (servo == true) {
        Serial.println("開く");
        servo_8.write(0);
      } else if (servo == false) {
        Serial.println("閉じる");
        servo_8.write(50);
      }
      servo = !servo;
    }
    else if ( results.value == 0x81DBD926) {
      Serial.println("放送キーON");
      sc = 1;
    }
    else if ( results.value == 0x81DB4DB2) {
      Serial.println("字幕キーON");
      sc = 2;
    }
    else if ( results.value == 0x81DB28D7 ) {
      Serial.println("^キーON");
      stepper1.step( 86 );    // 360°回転させる(2048ステップ)
      digitalWrite(PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
      digitalWrite(PIN2, LOW);
      digitalWrite(PIN3, LOW);
      digitalWrite(PIN4, LOW);

    }
    else if ( results.value == 0x81DBA857 ) {
      Serial.println("vキーON");
      stepper1.step( -86 );    // 360°回転させる(2048ステップ)
      digitalWrite(PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
      digitalWrite(PIN2, LOW);
      digitalWrite(PIN3, LOW);
      digitalWrite(PIN4, LOW);

    }
    else if ( results.value == 0x81DB8976 ) {
      Serial.println("音声キーON");
      digitalWrite(PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
      digitalWrite(PIN2, LOW);
      digitalWrite(PIN3, LOW);
      digitalWrite(PIN4, LOW);
      sc = 0;
    }
    else if ( results.value == 0x81DBF00F ) {
      Serial.println("入力キーON");
      dance = !dance;
      SMillis = millis();//500

      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);

    }
    else if ( results.value == 0x81DB30CF ) {
      Serial.println("電源キーON");
      Serial.println("RESET");
      delay(1000);
      resetFunc();

    }
    else Serial.println("未割り当てのキー");   // 未割り当てのキーが押された時

    Serial.print("IRコード: ");
    Serial.print(results.value, HEX);       // 16進数で受信値を出力
    Serial.print(",  ビット: ");
    Serial.println(results.bits);           // ビット数(受信値長)を出力
    Serial.println("");
    irrecv.resume();

  }
  if (sc == 1) {
    stepper1.step( 43 );    // 360°回転させる(2048ステップ)
    digitalWrite(PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
    digitalWrite(PIN2, LOW);
    digitalWrite(PIN3, LOW);
    digitalWrite(PIN4, LOW);// 950くらい

  } else if (sc == 2) {
    stepper1.step( -43 );   // -180°回転させる(-1024ステップ)
    digitalWrite(PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
    digitalWrite(PIN2, LOW);
    digitalWrite(PIN3, LOW);
    digitalWrite(PIN4, LOW);

  }


  if ( d8_data == 1 ) {
    if (dance == 0) {
      Serial.print("mic on");
      if (mic == true) {
        Serial.println("mic up");
        stepper1.step( 86 );    // 360°回転させる(2048ステップ)
        digitalWrite(PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
        digitalWrite(PIN2, LOW);
        digitalWrite(PIN3, LOW);
        digitalWrite(PIN4, LOW);
      } else if (mic == false) {
        Serial.println("mic down");
        stepper1.step( -86 );   // -180°回転させる(-1024ステップ)
        digitalWrite(PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
        digitalWrite(PIN2, LOW);
        digitalWrite(PIN3, LOW);
        digitalWrite(PIN4, LOW);
      }
      mic = !mic;
    }

  }

  if (dance == 1) {
    if (!(EMillis - SMillis > tempo)) { // 700-500 > 1000
      Serial.println("dancing");
      digitalWrite(IN1, dancing[0 + i]);
      digitalWrite(IN2, dancing[1 + i]);
      digitalWrite(IN3, dancing[2 + i]);
      digitalWrite(IN4, dancing[3 + i]);
      servo_8.write(dancing[4 + i]);
      stepper1.step(dancing[5 + i]);  // 360°回転させる(2048ステップ)  258/tempo
      digitalWrite(PIN1, LOW);  // 出力を停止(モーターへの電流を止め発熱を防ぐ)
      digitalWrite(PIN2, LOW);
      digitalWrite(PIN3, LOW);
      digitalWrite(PIN4, LOW);

    } else {
      SMillis = millis();
      if (i == 0) i = 7;
      else if (i == 7) i = 0;
    }

  }

  if (digitalRead(2) == HIGH) {
    Serial.println("ボタンキーON");
    if (BTempo) {
      STemp = millis();
      Serial.println("reading…");
      delay(100);
    } else {
      ETemp = millis();
      tempo = ETemp - STemp;
      Serial.print(tempo);
      Serial.println("/1000s");
      delay(100);
    }
    BTempo = !BTempo;
  }

  if (EMillis - whachDog >= WAIT) {
    Serial.println("RESET");
    delay(1000);
    resetFunc();
  }

  delay(100);
  EMillis = millis();//700
}
