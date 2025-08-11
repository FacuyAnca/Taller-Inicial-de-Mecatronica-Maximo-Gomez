#include <Arduino.h>
#include <PS4Controller.h>
#include <driver/ledc.h>                        // Librería ESP 32


// Informar la MAC del mando DS4 - Requiere MAC unicast - MAC multicast: comienzan con un número IMPAR. MAC unicast: comienzan con un número PAR.

   #define DS4mac "02:03:04:05:06:07"

// Sets the color of the controller's front light

   int r = 59;
   int g = 131;
   int b = 189;

// Implementacion PWM (porque ESP32 no admite la sentencia analogWrite)

   #define DEFAULT_LEDC_FREQ 20000             //(Frecuencia de base) For ESP32 The frequency range of LEDC is from 10Hz to 40MHz (TB6612FNG has maximum PWM switching frequency of 100kHz)
   #define DEFAULT_LEDC_RANGE LEDC_TIMER_8_BIT //(Presión del timer) Use 8 bits pressision for LEDC timer (permite hast 16 bits) (8 bits permite valores de 0 a 255)
 
// Asignación GPIO ESP32 para controlador de dos motores / int is read/write while const int is read-only 

   //const int M1_EN_L = 34;
   //const int M1_EN_R = 35;
   const int M1_PWM_L = 32;
   const int M1_PWM_R = 33;
 
   //const int M2_EN_L =25;
   //const int M2_EN_R = 26;
   const int M2_PWM_L = 27;
   const int M2_PWM_R = 14;
  
// Asignación de valores para cambios en arreglo {M1_EN_L, M1_EN_R, M2_EN_L, M2_EN_R}

   int Array1[] ={ 0, 0, 0, 0 };
   int Array2[] ={ 0, 0, 0, 0 };
   
// Variables de control de velocidad

   int Lx, Lxa, Ly, Lya;
   int px = 40, py = 40;
   float f1, f2;
   int v1, v2;

void setup()
{
   
   Serial.begin(115200);

   PS4.begin(DS4mac);
    
   if(!PS4.begin(DS4mac))  { Serial.println("Bluetooth not configured"); } else { Serial.println("Bluetooth configured"); }

   PS4.attachOnConnect (onConnected);
   PS4.setLed(r, g, b);
   //PS4.setFlashRate(100, 100); 

   ledc();
   
}

void loop()
{
   if(PS4.isConnected())
   {

      // Lx, Ly, Rx y Ry operan en el rango de -255/2 a +255/2

      Lx  =  2*PS4.data.analog.stick.lx; 
      Lxa =  255-abs(Lx);
      Ly  =  2*PS4.data.analog.stick.ly;
      Lya =  0;

      f1  =  1.00;
      f2  =  1.00;
        
      if (Lx>(+px)) f1  =  Lxa/255.00;
      if (Lx<(-px)) f2  =  Lxa/255.00;
            
      if (Ly>(+py)) Lya =  1;
      if (Ly<(-py)) Lya = -1;
        
      v1  =  abs(f1*PS4.data.analog.button.r2);
      v2  =  abs(f2*PS4.data.analog.button.r2);
      
      if (PS4.data.analog.button.r2 > 5); else     motorstop();
      {
         if (Lya > 0)                               forward ();
         if (Lya < 0)                               backward(); 
         if (PS4.data.button.right == 1)           turnright();
         if (PS4.data.button.left == 1)             turnleft();
      }

      // Entrega de información por pantalla
      
      if(PS4.data.button.triangle)
      {
         Serial.println((String) "Formulas " + "\tLx\t" + Lx + "\tLxa\t" + Lxa + "\tLy\t" + Ly + "\tLya\t" + Lya + "\tbL\t" + PS4.data.button.left 
            + "\tbR\t" + PS4.data.button.right  + "\tv1\t" + v1 + "\tv2\t" +v2);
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

// En lenguage C las subrutinas debe ser definidas previo a que ellas sean llamadas (aplica para archivos .ccp y no aplica para archivos .ino)

void onConnected()
{

   Serial.println("DS4 Connected");  
}

void ledc()
{
   
   //pinMode (M1_EN_L, OUTPUT);
   //pinMode (M1_EN_R, OUTPUT);
   pinMode (M1_PWM_L, OUTPUT);
   pinMode (M1_PWM_R, OUTPUT);

   //pinMode (M2_EN_L, OUTPUT);
   //pinMode (M2_EN_R, OUTPUT);
   pinMode (M2_PWM_L, OUTPUT);
   pinMode (M2_PWM_R, OUTPUT);

   ledcSetup (LEDC_CHANNEL_0, DEFAULT_LEDC_FREQ, DEFAULT_LEDC_RANGE); //Los parametros de ledcSetup son (Channel, Freq, Timer)
   ledcSetup (LEDC_CHANNEL_1, DEFAULT_LEDC_FREQ, DEFAULT_LEDC_RANGE); //Los parametros de ledcSetup son (Channel, Freq, Timer)
   ledcSetup (LEDC_CHANNEL_2, DEFAULT_LEDC_FREQ, DEFAULT_LEDC_RANGE); //Los parametros de ledcSetup son (Channel, Freq, Timer)
   ledcSetup (LEDC_CHANNEL_3, DEFAULT_LEDC_FREQ, DEFAULT_LEDC_RANGE); //Los parametros de ledcSetup son (Channel, Freq, Timer)

   ledcAttachPin(M1_PWM_L, LEDC_CHANNEL_0); //Los parametros requeridos por ledcAttachPin son (pin PWM, Channel)
   ledcAttachPin(M1_PWM_R, LEDC_CHANNEL_1); //Los parametros requeridos por ledcAttachPin son (pin PWM, Channel)
   ledcAttachPin(M2_PWM_L, LEDC_CHANNEL_2); //Los parametros requeridos por ledcAttachPin son (pin PWM, Channel)
   ledcAttachPin(M2_PWM_R, LEDC_CHANNEL_3); //Los parametros requeridos por ledcAttachPin son (pin PWM, Channel)
   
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
      // Asignación de valores para arreglo {M1_EN_L, M1_EN_R, M2_EN_L, M2_EN_R}

      Array2[0] = Array1[0]; Array2[1] = Array1[1]; Array2[2] = Array1[2]; Array2[3] = Array1[3];
   }
} 
