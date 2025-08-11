# 1 "C:\\Users\\Usuario\\AppData\\Local\\Temp\\tmpksq31x8g"
#include <Arduino.h>
# 1 "E:/23_Robot/21_Diseño_Control/ESP32+PS4+BTS7960+RD2/src/main.ino"
#include <Arduino.h>
#include <PS4Controller.h>
#include <driver/ledc.h>




   #define DS4mac "02:03:04:05:06:07"



   int r = 59;
   int g = 131;
   int b = 189;



   #define DEFAULT_LEDC_FREQ 20000
   #define DEFAULT_LEDC_RANGE LEDC_TIMER_8_BIT





   const int M1_PWM_L = 32;
   const int M1_PWM_R = 33;



   const int M2_PWM_L = 27;
   const int M2_PWM_R = 14;



   int Array1[] ={ 0, 0, 0, 0 };
   int Array2[] ={ 0, 0, 0, 0 };



   int Lx, Lxa, Ly, Lya;
   int px = 40, py = 40;
   float f1, f2;
   int v1, v2;
void setup();
void loop();
void onConnected();
void ledc();
void run();
void motorstop();
void forward ();
void backward ();
void turnleft ();
void turnright ();
void vector (int Array1[8]);
#line 45 "E:/23_Robot/21_Diseño_Control/ESP32+PS4+BTS7960+RD2/src/main.ino"
void setup()
{

   Serial.begin(115200);

   PS4.begin(DS4mac);

   if(!PS4.begin(DS4mac)) { Serial.println("Bluetooth not configured"); } else { Serial.println("Bluetooth configured"); }

   PS4.attachOnConnect (onConnected);
   PS4.setLed(r, g, b);


   ledc();

}

void loop()
{
   if(PS4.isConnected())
   {



      Lx = 2*PS4.data.analog.stick.lx;
      Lxa = 255-abs(Lx);
      Ly = 2*PS4.data.analog.stick.ly;
      Lya = 0;

      f1 = 1.00;
      f2 = 1.00;

      if (Lx>(+px)) f1 = Lxa/255.00;
      if (Lx<(-px)) f2 = Lxa/255.00;

      if (Ly>(+py)) Lya = 1;
      if (Ly<(-py)) Lya = -1;

      v1 = abs(f1*PS4.data.analog.button.r2);
      v2 = abs(f2*PS4.data.analog.button.r2);

      if (PS4.data.analog.button.r2 > 5); else motorstop();
      {
         if (Lya > 0) forward ();
         if (Lya < 0) backward();
         if (PS4.data.button.right == 1) turnright();
         if (PS4.data.button.left == 1) turnleft();
      }



      if(PS4.data.button.triangle)
      {
         Serial.println((String) "Formulas " + "\tLx\t" + Lx + "\tLxa\t" + Lxa + "\tLy\t" + Ly + "\tLya\t" + Lya + "\tbL\t" + PS4.data.button.left
            + "\tbR\t" + PS4.data.button.right + "\tv1\t" + v1 + "\tv2\t" +v2);
      }

      if(PS4.data.button.square)
      {
         Serial.println((String) "v1\t" + v1 +"\tv2\t" + v2 + "\tArray\t" + Array2[0] + "\t" + Array2[1] + "\t" + Array2[2] + "\t" + Array2[3]
            + "\tBattery\t" + PS4.data.status.battery
            + "\tCh\t" + ledcRead(LEDC_CHANNEL_0) + "\t" + ledcRead(LEDC_CHANNEL_1) + "\t" + ledcRead(LEDC_CHANNEL_2) + "\t" + ledcRead(LEDC_CHANNEL_3));
      }

      if(PS4.data.button.cross)
      {
      Serial.println((String) "L2\t" + PS4.data.button.l2 + "\t" + PS4.data.analog.button.l2 + "\tR2\t" + PS4.data.button.r2 + "\t" + PS4.data.analog.button.r2
            + "\tLx\t " + PS4.event.analog_move.stick.lx + "\t" +PS4.data.analog.stick.lx + "\tLy\t " + PS4.event.analog_move.stick.ly +"\t" + PS4.data.analog.stick.ly
            + "\tRx\t " + PS4.event.analog_move.stick.rx + "\t" +PS4.data.analog.stick.rx + "\tRy\t " + PS4.event.analog_move.stick.ry +"\t" + PS4.data.analog.stick.ry);
      }

   }

}



void onConnected()
{

   Serial.println("DS4 Connected");
}

void ledc()
{



   pinMode (M1_PWM_L, OUTPUT);
   pinMode (M1_PWM_R, OUTPUT);



   pinMode (M2_PWM_L, OUTPUT);
   pinMode (M2_PWM_R, OUTPUT);

   ledcSetup (LEDC_CHANNEL_0, DEFAULT_LEDC_FREQ, DEFAULT_LEDC_RANGE);
   ledcSetup (LEDC_CHANNEL_1, DEFAULT_LEDC_FREQ, DEFAULT_LEDC_RANGE);
   ledcSetup (LEDC_CHANNEL_2, DEFAULT_LEDC_FREQ, DEFAULT_LEDC_RANGE);
   ledcSetup (LEDC_CHANNEL_3, DEFAULT_LEDC_FREQ, DEFAULT_LEDC_RANGE);

   ledcAttachPin(M1_PWM_L, LEDC_CHANNEL_0);
   ledcAttachPin(M1_PWM_R, LEDC_CHANNEL_1);
   ledcAttachPin(M2_PWM_L, LEDC_CHANNEL_2);
   ledcAttachPin(M2_PWM_R, LEDC_CHANNEL_3);

   Serial.println("LEDC Ready");
}

void run()
{
   ledcWrite (LEDC_CHANNEL_0, v1 * Array2[0]);
   ledcWrite (LEDC_CHANNEL_1, v1 * Array2[1]);
   ledcWrite (LEDC_CHANNEL_2, v2 * Array2[2]);
   ledcWrite (LEDC_CHANNEL_3, v2 * Array2[3]);
}

void motorstop()
{
   int Array1[] ={ 0, 0, 0, 0 };
   vector (Array1);
   run ();
}

void forward ()
{
   int Array1[] ={ 0, 1, 0, 1 };
   vector (Array1);
   run ();
}

void backward ()
{
   int Array1[] ={ 1, 0, 1, 0 };
   vector (Array1);
   run ();
}

void turnleft ()
{
   int Array1[] ={ 1, 0, 0, 1 };
   vector (Array1);
   run ();
}

void turnright ()
{
   int Array1[] ={ 0, 1, 1, 0 };
   vector (Array1);
   run ();
}

void vector (int Array1[8])
{
   if ((Array2[0] != Array1[0]) || (Array2[1] != Array1[1]) || (Array2[2] != Array1[2]) || (Array2[3] != Array1[3]))
   {


      Array2[0] = Array1[0]; Array2[1] = Array1[1]; Array2[2] = Array1[2]; Array2[3] = Array1[3];
   }
}