unsigned char counter;
unsigned long temp[21];  // 時刻
unsigned long sub;
bool data_effect = true;  // 測定値が有効か
unsigned int heart_rate;
const int max_heartpluse_duty = 2000;

void setup() {
  // serial 通信開始
  Serial.begin(9600);
  Serial.println("Please ready your chest belt.");

  delay(5000);

  arrayInit();
  Serial.println("Heart rate test begin.");
  attachInterrupt(0, interrupt, RISING);  // 割り込み設定
}

void loop() {
}

// 心拍数の計算
void sum() {
  if (data_effect) {
    // 測定値が有効なら
    heart_rate = 1200000 / (temp[20] - temp[0]);  // 60*20*1000/20_total_time = 1200000/20_total_time

    Serial.print("Heart_rate_is: ");
    Serial.println(heart_rate);
  }
  data_effect = true;
}

// 割り込み処理
void interrupt() {
  temp[counter] = millis();
  Serial.println(counter, DEC);
  // Serial.println(temp[counter]);

  switch (counter) {
    case 0:
      sub = temp[counter] - temp[20];
      // Serial.println(sub);
      break;
    default:
      sub = temp[counter] - temp[counter - 1];
      // Serial.println(sub);
      break;
  }

  // timeout 処理
  if (sub > max_heartpluse_duty)
  {
    data_effect = false;
    counter = 0;
    Serial.println("Heart rate measure error,test will restart!");
    arrayInit();
  }

  // count 処理
  if (counter == 20 && data_effect) {
    // 21回分測定したら心拍数計算
    counter = 0;
    sum();
  } else if (counter != 20 && data_effect)
    counter++;
  else {
    counter = 0;
    data_effect = true;
  }
}

// 配列の初期化
void arrayInit() {
  for (unsigned char i = 0; i < 20; i++) {
    temp[i] = 0;
  }
  temp[20] = millis();
}