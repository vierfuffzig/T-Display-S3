#include "T_display.h"
#include "Definitions.h"
#include <LITTLEFS.h>

#ifndef T5_E_PAPER
char time_now[8]="00:00";
char time_now_sec[12];
int sat_sprite_position;
//void Boot_screen(void){};

/*
line-spacing for std font noto_sans_bold26 = 25 -> 10-35-60-85
for aerial30 = 30 -> 10-40-70-100
offset for 1.47" display rounded edges = 10x and 10y
*/

//void Sleep_screen(int choice){};
void Bat_level_Simon(int offset) {
  float bat_perc = 100 * (1 - (VOLTAGE_100 - RTC_voltage_bat) / (VOLTAGE_100 - VOLTAGE_0));
  if (bat_perc < 0) bat_perc = 0;
  if (bat_perc > 100) bat_perc = 100;

  int batW = 10;
  int batL = 25;
  int posX = TFT_HEIGHT - batW - 10;//-10 to respect rounded dsp frame corners
  int posY = TFT_WIDTH - batL - 10;
  int line = 2;
  int seg = 3;
  int segW = batW - 2 * line;
  int segL = (batL - 0.25 * batW - 2 * line - (seg - 1)) / seg;
  int color = TFT_GREEN;
  if (bat_perc < 33){color=TFT_YELLOW;}
  if (bat_perc < 5) {color=TFT_RED;}
  sprite.fillRoundRect(offset + posX, posY, 0.5 * batW, 0.25 * batW, 0,color);                 //battery top
  sprite.fillRoundRect(offset + posX - 0.25 * batW, posY + 0.25 * batW, batW, batL,0,color);  //battery body
  if (bat_perc < 67){sprite.fillRoundRect(offset + posX - 0.25 * batW + line, posY + 0.25 * batW + line, segW, segL,0, TFT_BLACK);}
  if (bat_perc < 33){sprite.fillRoundRect(offset + posX - 0.25 * batW + line, posY + 0.25 * batW + line + 1 * (segL + 1), segW, segL,0, TFT_BLACK);}
  if (bat_perc < 5) {sprite.fillRoundRect(offset + posX - 0.25 * batW + line, posY + 0.25 * batW + line + 2 * (segL + 1), segW, segL,0, TFT_BLACK);}

  /*if (bat_perc < 100) sprite.setCursor(130,147);//was 193
  else sprite.setCursor(130,147);//was 184
  
  sprite.print(RTC_voltage_bat+0.04,1);
  sprite.print("V ");
  sprite.print(int(bat_perc));
  sprite.print("%");*/
}
void Sats_level(int offset) {
  int posX = 105;//was 176
  int posY = 147; //was 114;  //-(circelL+2*circelS);
  int satnum = ubxMessage.navPvt.numSV;
  int color = TFT_GREEN;
  if (satnum < 5){color=TFT_YELLOW;}
  if (satnum < 2) {color=TFT_RED;}
  sprite.drawBitmap( posX, posY,ESP_Sat_22, 22, 22,TFT_BLACK,color);
  sprite.setCursor(posX - 25, posY);//tft.setCursor(posX - (satnum < 10 ? 10 : 19), posY);
  sprite.print(ubxMessage.navPvt.numSV);
}
int Time(int offset) {
  if (!update_time()) {
    sprite.setCursor(offset+10, 147);//was 114);
    sprite.print(time_now);
  }
  return 0;
}
int update_time() {
  int ret = 0;
  if (!NTP_time_set) {
    if (!Gps_time_set) {
      if (Set_GPS_Time(config.timezone)) Gps_time_set = 1;
    }
  }
  if ((!Gps_time_set && !NTP_time_set) || !getLocalTime(&tmstruct)) return 1;
  sprintf(time_now, "%02d:%02d", tmstruct.tm_hour, tmstruct.tm_min);
  sprintf(time_now_sec, "%02d:%02d:%02d", tmstruct.tm_hour, tmstruct.tm_min, tmstruct.tm_sec);
  return ret;
}

void InfoBar(int offset) {
  sprite.unloadFont();
  sprite.loadFont(Aerial20);
  sprite.setTextColor(TFT_CYAN);
  Bat_level_Simon(offset);
  Sats_level(offset);
  //if(ubxMessage.navPvt.numSV>4) M8_M10(offset);
  Time(offset);
  //sprite.pushSprite(0,0);
}
void M8_M10(int offset) {
  tft.setCursor(60 , 114);
  tft.print(gpsChip(0));
}
const char* gpsChip(int longname) {
  switch (config.ublox_type) {
    case M8_9600BD:
      return longname ? "M8 9.6Kbd" : "M8";
      break;
    case M8_38400BD:
      return longname ? "M8 38.4Kbd" : "M8";
      break;
    case M8_115200BD:
      return longname ? "M8 115.2Kbd" : "M8";
      break;  
    case M9_9600BD:
      return longname ? "M9 9.6Kbd" : "M9";
      break;
    case M9_38400BD:
      return longname ? "M9 38.4Kbd" : "M9";
      break;
    case M9_115200BD:
      return longname ? "M9 115.2Kbd" : "M9";
      break;  
    case M10_9600BD:
      return longname ? "M10 9.6Kbd" : "M10";
      break;
    case M10_38400BD:
      return longname ? "M10 38.4Kbd" : "M10";
      break;
    case M10_115200BD:
      return longname ? "M10 115.2Kbd" : "M10";
      break;  
    default:
      return "unknown";
      break;
  }
}  
void speed_items(String Item1, String Item2, String ItemBold, float Value1, float Value2, float ValueBold, int Decs1, int Decs2, int DecsBold) {
  sprite.fillSprite(TFT_BLACK);
  sprite.setTextColor(TFT_CYAN);
  sprite.unloadFont();
  sprite.loadFont(Noto_Sans_Bold26);
  sprite.setCursor(10,10);
  sprite.print(Item1);
  sprite.unloadFont();
  sprite.loadFont(Aerial30);
  sprite.setTextColor(TFT_WHITE);
  sprite.print(Value1,Decs1);
  sprite.unloadFont();
  sprite.loadFont(Noto_Sans_Bold26);
  sprite.setCursor(170,10);
  sprite.setTextColor(TFT_CYAN);
  sprite.print(Item2);
  sprite.unloadFont();
  sprite.setTextColor(TFT_WHITE);
  sprite.loadFont(Aerial30);
  if (config.field_actual == SPEED3) {
    int smins = (millis() - start_logging_millis) / 60000;
    int shrs = smins / 60;
    smins %= 60;
  sprite.printf("%d:%02d\n",shrs,smins);
  }
  else {
    sprite.println(Value2,Decs2);
  }
  sprite.setCursor(10,90);
  sprite.unloadFont();
  sprite.loadFont(Noto_Sans_Bold26);
  sprite.setTextColor(TFT_CYAN);
  sprite.print(ItemBold);
  sprite.unloadFont();
  sprite.setCursor(80,140);
  sprite.setFreeFont(&FreeSansBold60pt7b);
  sprite.setTextColor(TFT_WHITE);
  sprite.print(ValueBold,DecsBold);
  sprite.pushSprite(0,0);
}
 void Stats_4lines(String Message1, String Message2, String Message3, String Message4, float Value1, float Value2, float Value3, float Value4) {
  #define STAT4_ROW2 170
  #define DIS_WIDTH 240
    sprite.fillSprite(TFT_BLACK);
    sprite.setCursor(10,10);
    sprite.unloadFont();sprite.loadFont(Noto_Sans_Bold26);sprite.setTextColor(TFT_CYAN);
    sprite.print(Message1);sprite.setCursor(STAT4_ROW2,10);sprite.unloadFont();sprite.loadFont(Aerial30);sprite.setTextColor(TFT_WHITE);sprite.println(Value1,2);
    //sprite.drawLine(10, sprite.getCursorY() - 4,DIS_WIDTH, sprite.getCursorY() - 4, TFT_PINK);
    sprite.setCursor(10,40);
    sprite.unloadFont();sprite.loadFont(Noto_Sans_Bold26);sprite.setTextColor(TFT_CYAN);
    sprite.print(Message2);sprite.setCursor(STAT4_ROW2,sprite.getCursorY());sprite.unloadFont();sprite.loadFont(Aerial30);sprite.setTextColor(TFT_WHITE);sprite.println(Value2,2);
    //sprite.drawLine(10, sprite.getCursorY() - 4,DIS_WIDTH, sprite.getCursorY() - 4, TFT_PINK);
    sprite.setCursor(10,70);
    sprite.unloadFont();sprite.loadFont(Noto_Sans_Bold26);sprite.setTextColor(TFT_CYAN);
    sprite.print(Message3);sprite.setCursor(STAT4_ROW2,sprite.getCursorY());sprite.unloadFont();sprite.loadFont(Aerial30);sprite.setTextColor(TFT_WHITE);sprite.println(Value3,2); 
    //sprite.drawLine(10, sprite.getCursorY() - 4,DIS_WIDTH, sprite.getCursorY() - 4, TFT_PINK);
    sprite.setCursor(10,100);
    sprite.unloadFont();sprite.loadFont(Noto_Sans_Bold26);sprite.setTextColor(TFT_CYAN);
    sprite.print(Message4);sprite.setCursor(STAT4_ROW2,sprite.getCursorY());sprite.unloadFont();sprite.loadFont(Aerial30);sprite.setTextColor(TFT_WHITE);sprite.println(Value4,2); 
    //sprite.drawLine(10, sprite.getCursorY() - 4,DIS_WIDTH, sprite.getCursorY() - 4, TFT_PINK); 
    Bat_level_Simon(0); 
    sprite.pushSprite(0,0); 
  }  
void Best_5_runs(String Message, GPS_speed M) {
  sprite.unloadFont();
  sprite.fillSprite(TFT_BLACK);
  sprite.setCursor(10, 10);
  for (int i = 0; i < 5; i++) {
    sprite.loadFont(Aerial20);
    sprite.setTextColor(TFT_CYAN);
    sprite.print(Message);sprite.print(i+1);sprite.print("   ");
    sprite.unloadFont();
    sprite.loadFont(Aerial30);
    sprite.setTextColor(TFT_WHITE);
    sprite.print(M.avg_speed[9 - i] * calibration_speed, 1);
    sprite.setTextColor(TFT_CYAN);
    sprite.print(" : ");
    sprite.setTextColor(TFT_WHITE);
    sprite.printf("%02d:%02d\n",M.time_hour[9 - i],M.time_min[9 - i]);
    //sprite.drawLine(10, sprite.getCursorY() - 6, 260, sprite.getCursorY() - 6, TFT_RED);
    sprite.setCursor(10,40 + (i * 30));
  }
  Bat_level_Simon(0);
  sprite.pushSprite(0,0);
}
void Best_5_runs_S(String Message, GPS_time S) {
  sprite.unloadFont();
  sprite.fillSprite(TFT_BLACK);
  sprite.setCursor(10, 10);
  for (int i = 0; i < 5; i++) {
    sprite.loadFont(Aerial20);
    sprite.setTextColor(TFT_CYAN);
    sprite.print(Message);sprite.print(i+1);sprite.print("   ");
    sprite.unloadFont();
    sprite.loadFont(Aerial30);
    sprite.setTextColor(TFT_WHITE);
    sprite.print(S.avg_speed[9 - i] * calibration_speed, 1);
    sprite.setTextColor(TFT_CYAN);
    sprite.print(" : ");
    sprite.setTextColor(TFT_WHITE);
    sprite.printf("%02d:%02d\n",S.time_hour[9 - i],S.time_min[9 - i]);
    //sprite.drawLine(0, sprite.getCursorY() - 6, 260, sprite.getCursorY() - 6, TFT_BLUE);
    sprite.setCursor(10,40 + (i * 30));
  }
  Bat_level_Simon(0); 
  sprite.pushSprite(0,0);
}
void Best_5_Alfas_A(String Message, Alfa_speed A) {
  sprite.unloadFont();
  sprite.fillSprite(TFT_BLACK);
  sprite.setCursor(10, 10);
  for (int i = 0; i < 5; i++) {
    sprite.loadFont(Aerial20);
    sprite.setTextColor(TFT_CYAN);
    sprite.print(Message);sprite.print(i+1);sprite.print("   ");
    sprite.unloadFont();
    sprite.loadFont(Aerial30);
    sprite.setTextColor(TFT_WHITE);
    sprite.print(A.avg_speed[9 - i] * calibration_speed, 1);
    sprite.setTextColor(TFT_CYAN);
    sprite.print(" : ");
    sprite.setTextColor(TFT_WHITE);
    sprite.printf("%02d:%02d\n",A.time_hour[9 - i],A.time_min[9 - i]);
    //sprite.drawLine(0, sprite.getCursorY() - 6, 260, sprite.getCursorY() - 6, TFT_BLUE);
    sprite.setCursor(10,40 + (i * 30));
  }
  Bat_level_Simon(0);
  sprite.pushSprite(0,0);
}

void Boot_Screen1(float lipo_voltage){
  if((!sdOK)&(!LittleFS_OK)){
    tft.init();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);
    sprite.createSprite(TFT_HEIGHT,TFT_WIDTH);
    sprite2.createSprite(50, 50);
    sprite.fillScreen(TFT_BLACK);
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);
    sprite.setCursor(10, 10);
    sprite.setTextWrap(false);
    sprite.setTextColor(TFT_YELLOW);
    sprite.unloadFont();
    sprite.loadFont(Aerial30);
    sprite.println("ESP-GPS booting");
    sprite.unloadFont();
    sprite.loadFont(Noto_Sans_Bold26);
    /*int color= TFT_GREEN;
    if(lipo_voltage<MINIMUM_VOLTAGE+0.5)color=TFT_YELLOW;
    if(lipo_voltage<MINIMUM_VOLTAGE+0.3)color=TFT_RED;
    sprite.setCursor(10, 40);
    sprite.setTextColor(color);
    sprite.printf("Bat: %.2f",lipo_voltage);*/
    sprite.setCursor(10, 135);
    sprite.setTextColor(TFT_WHITE);
    sprite.print("FW ");sprite.print(SW_version);
    Bat_level_Simon(0);
    sprite.pushSprite(0,0);
    for (int pos=0;pos<240;pos++){
      sprite2.fillRect(0, 0, 50, 48, TFT_BLACK);
      sprite2.drawBitmap(2, 0, ESP_GPS_logo, 48, 48, TFT_BLACK, TFT_CYAN);
      sprite2.pushSprite(pos,60);
      delay(5);
      }
    sprite2.deleteSprite();  
    }
    else{
      //int Mbytes=freeSpace;
      sprite.setCursor(10,10);
      sprite.unloadFont();
      sprite.loadFont(Aerial30);
      sprite.setTextColor(TFT_YELLOW);
      sprite.fillScreen(TFT_BLACK);
      sprite.println("ESP-GPS booting");
      sprite.unloadFont();
      sprite.loadFont(Noto_Sans_Bold26);
      sprite.setTextColor(TFT_WHITE);
      sprite.setCursor(10,35);
      //if (Logtime_left(Free_space()) < 300) sprite.setTextColor(TFT_YELLOW, TFT_BLACK);
      //if (Logtime_left(Free_space()) < 120) sprite.setTextColor(TFT_RED, TFT_BLACK);
      sprite.loadFont(Noto_Sans_Bold26);
      //sprite.printf("Logtime: %d h", Logtime_left(Free_space()) / 60);
      cursor_y=sprite.getCursorY();
      sprite.unloadFont();
      Bat_level_Simon(0);
      sprite.pushSprite(0,0); 
    }   
}
void Off_screen(int choice){
  int smins = (millis() - start_logging_millis) / 60000;
    int shrs = smins / 60;
    smins %= 60;
  sprite.fillSprite(TFT_BLACK);
  sprite.setTextColor(TFT_YELLOW);
  sprite.unloadFont();
  sprite.loadFont(Aerial30);
  sprite.setCursor(10,10);
  sprite.println("ESP-GPS off");
  sprite.unloadFont();
  sprite.loadFont(Noto_Sans_Bold26);
  sprite.setCursor(10,40);
  sprite.setTextColor(TFT_CYAN);
  sprite.print("2sMax: ");sprite.print(RTC_max_2s, 1);sprite.println(" kn");
  sprite.setCursor(10,65);
  sprite.print("5x10: ");sprite.print(RTC_avg_10s, 1);sprite.println(" kn");
  sprite.setCursor(10,90);
  sprite.print("Time: ");sprite.printf("%d:%02d\n",shrs,smins);
  sprite.setCursor(10,115);
  sprite.print("Dist: ");sprite.print(Ublox.total_distance / 1000000, 0);sprite.println(" km");
  Bat_level_Simon(0);
  sprite.pushSprite(0,0);
}

//****************************************************************************************************************************************  
void Update_screen(int screen){
  if(screen==WIFI_STATION){
    //int Mbytes=freeSpace;
    sprite.fillSprite(TFT_BLACK);
    sprite.setTextColor(TFT_YELLOW);
    sprite.unloadFont();
    sprite.loadFont(Aerial30);
    sprite.setCursor(10,10);
    sprite.println("ESP-GPS connect");
    sprite.unloadFont();
    sprite.setCursor(10,40);
    sprite.setTextColor(TFT_WHITE);
    //if (Logtime_left(Free_space()) < 300) sprite.setTextColor(TFT_YELLOW, TFT_BLACK);
    //if (Logtime_left(Free_space()) < 120) sprite.setTextColor(TFT_RED, TFT_BLACK);
    sprite.loadFont(Noto_Sans_Bold26);
    sprite.printf("Logtime: %d h", Logtime_left(Free_space()) / 60);
    sprite.setCursor(10,65);
    sprite.setTextColor(TFT_CYAN, TFT_BLACK);
    sprite.print("Search ");
    sprite.println(actual_ssid);
    //sprite.println("             ");
    sprite.setCursor(10,90);
    //sprite.setTextColor(TFT_CYAN);
    sprite.print("for ");
    sprite.print(wifi_search);
    sprite.println(" s");
    Bat_level_Simon(0);
    sprite.pushSprite(0,0);
    }
//**************************************************************************************************************************************************       
  if(screen==WIFI_SOFT_AP){
    //int Mbytes=freeSpace;
    sprite.fillSprite(TFT_BLACK);
    sprite.setTextColor(TFT_YELLOW);
    sprite.unloadFont();
    sprite.loadFont(Aerial30);
    sprite.setCursor(10,10);
    sprite.println("ESP-GPS connect");
    sprite.unloadFont();
    sprite.setTextColor(TFT_WHITE);
    sprite.setCursor(10,40);
    sprite.loadFont(Noto_Sans_Bold26);
    //sprite.printf("Logspace: %d h", Logtime_left(Free_space()) / 60);
    sprite.setTextColor(TFT_CYAN);
    sprite.loadFont(Noto_Sans_Bold26);
    sprite.setCursor(10,65);
    sprite.print("AP active for: ");
    sprite.print(wifi_search);
    sprite.println("     ");
    sprite.setCursor(10,90);
    sprite.print(soft_ap_ssid);
    sprite.println("       ");
    Bat_level_Simon(0);
    sprite.pushSprite(0,0);
  }
//**************************************************************************************************************************************************    
  if(screen==WIFI_ON) {
    //int Mbytes=freeSpace;
    sprite.fillSprite(TFT_BLACK);
    sprite.setTextColor(TFT_YELLOW);
    sprite.unloadFont();
    sprite.loadFont(Aerial30);
    sprite.setCursor(10,10);
    sprite.println("ESP-GPS connect");
    sprite.unloadFont();
    sprite.setTextColor(TFT_WHITE);
    sprite.setCursor(10,40);
    sprite.loadFont(Noto_Sans_Bold26);
    //sprite.printf("Logspace: %d h", Logtime_left(Free_space()) / 60);
    sprite.setCursor(10,65);
    if (SoftAP_connection != true) {
      sprite.print("WiFi: ");
      sprite.println(actual_ssid);
    }
    if (SoftAP_connection == true) {
      sprite.print("AP: ");
      sprite.println(soft_ap_ssid);
    }
    sprite.setCursor(10,90);
    sprite.print("IP: ");
    sprite.println(IP_adress);
    sprite.setTextColor(TFT_CYAN);
    Bat_level_Simon(0);
    sprite.pushSprite(0,0);
  } 
//*************************************************************************************************************************************************

  if (screen == GPS_INIT_SCREEN) {
    sprite.fillSprite(TFT_BLACK);
    sprite.setTextColor(TFT_YELLOW);
    sprite.unloadFont();
    sprite.loadFont(Aerial30);
    sprite.setCursor(10,10);
    sprite.println("ESP-GPS ready");
    sprite.unloadFont();
    sprite.loadFont(Noto_Sans_Bold26);
    sprite.setTextColor(TFT_CYAN);
    if (config.ublox_type == 0xFF) {
      sprite.setCursor(10,40);
      sprite.print("GPS auto detect");
    } else if (!ubxMessage.monVER.hwVersion[0]) {
      sprite.setCursor(10,40);
      sprite.println("GPS initializing");
      sprite.setCursor(10,60);
      sprite.drawBitmap(sat_sprite_position, 110, ESP_Sat_22, 22, 22, TFT_BLACK, TFT_YELLOW);
      sprite.drawLine(sat_sprite_position, 110, sat_sprite_position, 58 + 22, TFT_BLACK);
      sat_sprite_position++;
      if (sat_sprite_position > 240) sat_sprite_position = 0;
      //delay(2);
    } else {
      sprite.setCursor(10,40);
      /*sprite.println("ESP-GPS initializing");
      sprite.setCursor(10,65);*/
      sprite.printf("%s rate: %dHz", gpsChip(1), config.sample_rate);
      sprite.println("");
      if (ubxMessage.navPvt.numSV < 5) {
        sprite.setCursor(10,60);
        int color_sat = TFT_RED;
        if (ubxMessage.navPvt.numSV > 1) color_sat = TFT_MAGENTA;
        if (ubxMessage.navPvt.numSV > 3) color_sat = TFT_YELLOW;
        sprite.print("Waiting for Sats");
        sprite.drawBitmap(sat_sprite_position, 110, ESP_Sat_22, 22, 22, TFT_BLACK, color_sat);
        sat_sprite_position++;
        if (sat_sprite_position > 240) sat_sprite_position = 0;
        delay(10);
      } else {
        /*sprite.setCursor(10,40);
        sprite.println("Ready for action !       ");*/
        sprite.setCursor(10,65);
        sprite.print("Move to start logging! ");
        /*if ((int)(calibration_speed * 100000) == 194) {
          sprite.print(config.start_logging_speed * 1.94384449, 1);
          sprite.print("kn to start logging!");
        }
        if ((int)(calibration_speed * 1000000) == 3600) {
          sprite.print(config.start_logging_speed * 3.6, 1);
          sprite.print("km/h to start logging!");
        }*/
      }
    }
    InfoBar(0);
    sprite.pushSprite(0,0); 
  }   
//*********************************************************************************************************************************************************************
  if(screen==SPEED) {
    if (config.field_actual == SPEED1) {
    speed_items("2sM: ", "Avg: ", "Spd: ", S2.display_max_speed * calibration_speed, S2.avg_5runs * calibration_speed, gps_speed * calibration_speed,1,1,1);
    }
  if (config.field_actual == SPEED2) {
    speed_items("10sM: ", "Avg: ", "Last: ", S10.display_max_speed * calibration_speed, S10.avg_5runs * calibration_speed, S10.display_last_run * calibration_speed,1,1,1);
    }
  if (config.field_actual == SPEED3) {
    int dis_decs = 1;
    if ((Ublox.total_distance / 1000.0/1000.0)>99.9) {
      dis_decs = 0;
    }
    float session_time = 0;//(millis() - start_logging_millis) / 60000;
    speed_items("2sM: ", "time: ", "Dst: ", S2.display_max_speed * calibration_speed, session_time, Ublox.total_distance / 1000.0/1000.0,1,0,dis_decs);
    }
  if (config.field_actual == SPEED4) {
    int dis_decs = 1;
    if ((Ublox.total_distance / 1000.0/1000.0)>99.9) {
      dis_decs = 0;
    }
    speed_items("Alfa: ", "1/2h: ", "Dst: ", A500.avg_speed[9] * calibration_speed, S1800.display_max_speed * calibration_speed, Ublox.total_distance / 1000.0/1000.0,1,1,dis_decs);
    }
  }
    
//****************************************************************************************************************************************************************************
  if(screen==STATS1){
    int smins = (millis() - start_logging_millis) / 60000;
    int shrs = smins / 60;
    smins %= 60;
    #define ROW1 80
    #define ROW2 160
    #define ROW3 220
    #define DIS_WIDTH 310 //was 240 for noto_sans_bold_26
    sprite.fillSprite(TFT_BLACK);
    //sprite.unloadFont();sprite.loadFont(Aerial30); //Noto_Sans_Bold26);
    sprite.unloadFont();sprite.loadFont(Noto_Sans_Bold26);
    sprite.setTextColor(TFT_CYAN);
    // line1
    sprite.setCursor(10,10);sprite.print("2s:");sprite.unloadFont();sprite.setTextColor(TFT_WHITE);sprite.loadFont(Aerial30);sprite.setCursor(ROW1,10);sprite.println(S2.display_max_speed * calibration_speed,1);sprite.unloadFont();sprite.setTextColor(TFT_CYAN);sprite.loadFont(Noto_Sans_Bold26);
    sprite.setCursor(ROW2,10);sprite.print("alfa:");sprite.unloadFont();sprite.setTextColor(TFT_WHITE);sprite.loadFont(Aerial30);sprite.setCursor(ROW3,10);sprite.println(A500.avg_speed[9] * calibration_speed,1);sprite.unloadFont();sprite.setTextColor(TFT_CYAN);sprite.loadFont(Noto_Sans_Bold26);
    //sprite.drawLine(10, sprite.getCursorY() - 4,DIS_WIDTH, sprite.getCursorY() - 4, TFT_PINK);
    // line 2
    sprite.setCursor(10,40);sprite.print("5.10:");sprite.unloadFont();sprite.setTextColor(TFT_WHITE);sprite.loadFont(Aerial30);sprite.setCursor(ROW1,sprite.getCursorY());sprite.print(S10.avg_5runs * calibration_speed, 1);sprite.unloadFont();sprite.setTextColor(TFT_CYAN);sprite.loadFont(Noto_Sans_Bold26);
    sprite.setCursor(ROW2,sprite.getCursorY());sprite.print("1/2h:");sprite.setTextColor(TFT_WHITE);sprite.loadFont(Aerial30);sprite.setCursor(ROW3,sprite.getCursorY());sprite.println(S1800.display_max_speed* calibration_speed,1);sprite.unloadFont();sprite.setTextColor(TFT_CYAN);sprite.loadFont(Noto_Sans_Bold26);
    //sprite.drawLine(10, sprite.getCursorY() - 4,DIS_WIDTH, sprite.getCursorY() - 4, TFT_PINK);
    // line 3
    sprite.setCursor(10,70);sprite.print("250:");sprite.unloadFont();sprite.setTextColor(TFT_WHITE);sprite.loadFont(Aerial30);sprite.setCursor(ROW1,sprite.getCursorY());sprite.print(M250.display_max_speed * calibration_speed,1);sprite.unloadFont();sprite.setTextColor(TFT_CYAN);sprite.loadFont(Noto_Sans_Bold26);
    sprite.setCursor(ROW2,sprite.getCursorY());sprite.print("1h:");sprite.setTextColor(TFT_WHITE);sprite.loadFont(Aerial30);sprite.setCursor(ROW3,sprite.getCursorY());sprite.println(S3600.display_max_speed* calibration_speed,1);sprite.unloadFont();sprite.setTextColor(TFT_CYAN);sprite.loadFont(Noto_Sans_Bold26);
    //sprite.drawLine(10, sprite.getCursorY() - 4,DIS_WIDTH, sprite.getCursorY() - 4, TFT_PINK);
    // line 4
    sprite.setCursor(10,100);sprite.print("500:");sprite.unloadFont();sprite.setTextColor(TFT_WHITE);sprite.loadFont(Aerial30);sprite.setCursor(ROW1,sprite.getCursorY());sprite.print(M500.display_max_speed * calibration_speed,1);sprite.unloadFont();sprite.setTextColor(TFT_CYAN);sprite.loadFont(Noto_Sans_Bold26);
    sprite.setCursor(ROW2,sprite.getCursorY());sprite.print("Dst: ");sprite.setTextColor(TFT_WHITE);sprite.loadFont(Aerial30);sprite.setCursor(ROW3,sprite.getCursorY());sprite.println(Ublox.total_distance / 1000.0/1000.0,1);sprite.unloadFont();sprite.setTextColor(TFT_CYAN);sprite.loadFont(Noto_Sans_Bold26);
    //sprite.drawLine(10, sprite.getCursorY() - 4,DIS_WIDTH, sprite.getCursorY() - 4, TFT_PINK);
    // line 5
    sprite.setCursor(10,130);sprite.print("NM:");sprite.unloadFont();sprite.setTextColor(TFT_WHITE);sprite.loadFont(Aerial30);sprite.setCursor(ROW1,sprite.getCursorY());sprite.print(M1852.display_max_speed * calibration_speed,1);sprite.unloadFont();sprite.setTextColor(TFT_CYAN);sprite.loadFont(Noto_Sans_Bold26);
    sprite.setCursor(ROW2,sprite.getCursorY());sprite.print("time:");sprite.setTextColor(TFT_WHITE);sprite.loadFont(Aerial30);sprite.setCursor(ROW3,sprite.getCursorY());sprite.printf("%d:%02d\n",shrs,smins);sprite.unloadFont();sprite.setTextColor(TFT_CYAN);sprite.loadFont(Noto_Sans_Bold26);
    //sprite.drawLine(10, sprite.getCursorY() - 4,DIS_WIDTH, sprite.getCursorY() - 4, TFT_PINK);

    Bat_level_Simon(0);
    sprite.pushSprite(0,0);
  }
if (screen == STATS2) {
    Stats_4lines("Dist: ", "1852m: ", "1hour: ", "Alfa: ", Ublox.total_distance / 1000000, M1852.display_max_speed * calibration_speed, S3600.display_max_speed * calibration_speed, A500.avg_speed[9] * calibration_speed);
  }
if (screen == STATS3) {
    Stats_4lines("100m: ", "250m: ", "500m: ", "2s: ",M100.display_max_speed * calibration_speed, M250.display_max_speed * calibration_speed,M500.display_max_speed * calibration_speed,S2.display_max_speed * calibration_speed);
  }  
if (screen == STATS4) {
    Stats_4lines("100m: ", "250m: ", "500m: ", "Alfa: ",M100.display_max_speed * calibration_speed, M250.display_max_speed * calibration_speed,M500.display_max_speed * calibration_speed, A500.avg_speed[9] * calibration_speed);
  }
if(screen==STATS5) {Best_5_runs_S("10s", S10) ;}
if(screen==STATS6) {Best_5_runs("250m", M250) ;}
if(screen==STATS7) {Best_5_runs("500m", M500) ;}  
if(screen==STATS8) {Best_5_Alfas_A("Alfa", A500) ;}  
}  
#else

#endif
