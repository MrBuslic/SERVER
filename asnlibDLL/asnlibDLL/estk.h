#ifndef __ESTK_H
#define __ESTK_H

#define _ESTK_UNIX   10001
#define _ESTK_WIND   10002
#define _ESTK_DLL    10003
#define _ESTK_SYS    _ESTK_DLL // Windows или UXIX-системы
/*
#ifdef _MSC_VER
#undef  _ESTK_SYS
#define _ESTK_SYS    _ESTK_WIND
#endif
*/
#if _ESTK_SYS == _ESTK_WIND
#ifndef _MSC_VER
#define  DLL_E __declspec(dllexport)
#endif
#ifdef _MSC_VER
#define  DLL_E
#ifdef _WIN32
#pragma warning(disable:4996)  // Предупреждение о том, что функции небезопасны
#endif
#endif

#define  DLL_Z
#define  _ESTK_PACK
#endif
#if _ESTK_SYS == _ESTK_DLL
#define  DLL_E
#define  DLL_Z *
#define  _ESTK_PACK

void estkdll_Destroy(void);
int  estkdll_Init   (char*);

#endif
#if _ESTK_SYS == _ESTK_UNIX
#define  DLL_E
#define  DLL_Z
#define  _ESTK_PACK __attribute__ ((packed))
#endif

#define EXT extern
#define DBL double
#define INT int
#define UNT unsigned int
#define VOI void
#define CHR char
#define UCH unsigned char
#define SNT short int

#define DLL_EXPORT DLL_E

#ifdef __cplusplus
EXT "C"{
#endif

#include <stdio.h>
#include <stdlib.h>
#ifdef _MSC_VER
#define _USE_MATH_DEFINES
#endif
#include <math.h>
#include <string.h>
#include <ctype.h>
#if _ESTK_SYS == _ESTK_WIND
#include <conio.h>
#endif

// http://hpiers.obspm.fr/eop-pc/products/matrice/matrice.html                - отладка матрицы перевода J2000-> Гринвич
// http://tai.bipm.org/iers/conv2003/conv2003_c5.html                         - коды программ для перевода систем координат
// http://omniweb.gsfc.nasa.gov/vitmo/msis_vitmo.html                         - отладка атмосферы MSIS-E-90 Atmosphere Model
// ftp://nssdcftp.gsfc.nasa.gov/models/atmospheric/msis/                      - коды модели атмосферы
// http://maia.usno.navy.mil/ser7/finals.all                                  - таблицы
// http://maia.usno.navy.mil/ser7/finals2000A.data                            - таблицы
// http://maia.usno.navy.mil/ser7/tai-utc.dat                                 - таблицы
// ftp://ssd.jpl.nasa.gov/pub/eph/planets/ascii/                              - ежегодники, но их необходимо конвертировать
// ftp://ssd.jpl.nasa.gov/pub/eph/planets/                                    - исходники ежегодника
// http://ssd.jpl.nasa.gov/horizons.cgi#top                                   - отладка планетария
// http://omniweb.gsfc.nasa.gov/vitmo/msis_vitmo.html                         - MSISE отладка атмосферы MSIS-E-90 Atmosphere Model
// ftp://nssdcftp.gsfc.nasa.gov/models/atmospheric/msis/                      - MSISE коды модели атмосферы
// http://www.brodo.de/space/nrlmsise/index.html                              - MSISE обновление кода (тут последние РАБОТАЮЩИЕ!!! исходники)
// ftp://ftp.ngdc.noaa.gov/STP/SOLAR_DATA/SOLAR_RADIO/FLUX/                   - Индексы солнечной активности
// http://nssdc.gsfc.nasa.gov/planetary/planets/mercurypage.html              - Планетарий

// Госты атмосферы
// ГОСТ P 22721-77
// ГОСТ 26545.115-84 Редакция 1990 г.
// ГОСТ Р 25645.000-2001
// ГОСТ Р 25645.166-2004

#define estkVERSION          "13.8"
#define estkVERSION_DATE     "28 марта 2012 г."

#define estkTAIUTCFNAME      "tai-utc.dat"                             // http://maia.usno.navy.mil/ser7/tai-utc.dat
#define estkFINALSFNAME      "finals.all"                              // http://maia.usno.navy.mil/ser7/finals.all
#define estkFINALS2000AFNAME "finals2000A.data"                        // http://maia.usno.navy.mil/ser7/finals2000A.data
#define estkPZ90_36FNAME     "pz90_to36.ascii"                         // модель ПЗ-90
#define estkPZ90_2_360FNAME  "pz2002_to360.ascii"                      // модель ПЗ-90-2
#define estkEGM96FNAME       "egm96_to360.ascii"                       // модель EGM96
#define estkEGM2008FNAME     "egm2008_to360.ascii"                     // модель EGM2008
#define estkGMT2FNAME        "GMT2_to17.ascii"                         // модель GMT2
#define estkJGM1FNAME        "JGM1_to70.ascii"                         // модель JGM1
#define estkJGM2FNAME        "JGM2_to70.ascii"                         // модель JGM2
#define estkJGM3FNAME        "JGM3_to70.ascii"                         // модель JGM3

#define estkMarsBALMINOFNAME "balmino_to18.ascii"                      // Гравитационная модель Марса
#define estkMarsGMM2BFNAME   "gmm2b_to80.ascii"
#define estkMars2001KFNAME   "m2001k_to12.ascii"
#define estkMars50CFNAME     "mars50c_to50.ascii"
#define estkMars8FNAME       "mars8_to8.ascii"

#define estkDeJPL403FNAME    "deEphem.403"
#define estkDeJPL405FNAME    "deEphem.405"
#define estkDeJPL414FNAME    "deEphem.414"
#define estkDeJPL421FNAME    "deEphem.421"
#define estkDeJPL422FNAME    "deEphem.422"
#define estkDeJPL423FNAME    "deEphem.423"
//#define estkSOLARFNAME       "solargeo.dat"
//#define estkSOLARFNAME       "solarinex_long.txt"
#define estkSOLARFNAME       "solarinex.txt"

#define iauMJD0             2400000.5          // Добавка к внутреннему представлению
#define jplEPOCH1950        2433282.5          // Эпоха 1950 года
#define iauEPOCH2000        2451545.0          // Эпоха J2000

#define iauGPS_UE           7.2921151467e-5    // Угловая скорость вращения Земли рад/сек
#define estkAU_ASTRO        149597899920.      // Среднее расстояние между Землей и Солнцем, астрономическая единица [м]
#define estkMU_PHOBOS       7.158000000000000e-07 // MU Фобоса   тыс.км.^3/тыс.сек.^2 (данные ИПМ)

#define estkVEL_C           2.99792458e+8     // скорость света [м/c]
#define DLT_EPH             32.184            // эфемеридная поправка в сек
#define DLT_EPH_ERROR       (DLT_EPH/86400.)  // эфемеридная поправка в юлианском представлении, для пользования Ежегодником

#define estkGLN_MU_EARTH    3986004.400e+8    // MU Земли [м^3/с^2] в ИКД ГЛОНАСС
#define estkGLN_EARTHRADIUS 6378136.          // Экваториальный рад. Земли [м] в ИКД ГЛОНАСС
#define estkGLN_UE          7.292115e-05      // Угловая скорость вращения Земли рад/сек в ИКД ГЛОНАСС
#define estkGLN_L1          1602.00e+06       // Несущая частота ГЛОНАСС L1 в Гц
#define estkGLN_L2          1246.00e+06       // Несущая частота ГЛОНАСС L2 в Гц
#define estkGLN_DL1         562.5e+03         // Смещение несущей частоты ГЛОНАСС L1 в Гц
#define estkGLN_DL2         437.5e+03         // Смещение несущей частоты ГЛОНАСС L2 в Гц
#define estkGLN_C20         -4.8416495e-04    // Нормированный коэффициент C20 ПЗ-90
#define estkGLN_J02         (-sqrt(5.)*estkGLN_C20)     // вторая зональная гармоника  ПЗ-90 С20(нормир)*(-sqrt(5))

#define estkGPS_MU_EARTH    3986005.000e+8    // MU Земли [м^3/с^2] в ИКД GPS
#define estkGPS_EARTHRADIUS 6378136.          // Экваториальный рад. Земли [м] в ИКД GPS
#define estkGPS_UE          iauGPS_UE         // Угловая скорость вращения Земли рад/сек в ИКД GPS
#define estkGPS_L1          1575.42e+06       // Несущая частота GPS L1 в Гц
#define estkGPS_L2          1227.60e+06       // Несущая частота GPS L2 в Гц
#define iauSECtoRAD        (M_PI/(180.*3600.))//Из секунд в радианы
#define iauTHJ             36525.             //Число дней в юлианском столетии

#define estk_ATM_G         9.80665           // Ускорение силы тяжести м/с^2
#define estk_ATM_N0        1.5               // Коеффициент для расчета плотности атмосферы  б/р
#define estk_ATM_N1        0.006             // Коеффициент для расчета плотности атмосферы км^(-1)
#define estk_ATM_OMSUN     6.300388008
#define estk_ATM_WW        0.00159281702213
#define estk_EPOCH1900     2415020.5
#define estk_DT_F_10_7     (-1.7*86400.)
#define estk_DT_KP         (-0.6*86400.)
#define estk_RO0           1.58868e-8
#define estkRE1981         6378140.                //средний радиус Земли для ГОСТ 4401-81
#define estkCRE1977        0.00335289187           // отношение радиусов Земли ГОСТ 1977 года

#define msiseDGTR  0.0174533
#define msiseDR    0.0172142
#define msiseHR    0.2618
#define msiseSR    7.2722e-5
#define msiseRGAS  831.4

#define estkGLNNUM     24                    // максимальное количество НКА ГЛОНАСС в группировке
#define estkGPSNUM     32                    // максимальное количество НКА GPS     в группировке
#define rnxMAXCHNL     24                    // Максимальное количество каналов измерителя в формате RINEX
#define estkMAXINVMATR 15                    //максимальная размерность матрицы для обращения [estkMAXINVMATR x estkMAXINVMATR]

#define estk_gpscode_DIMSUPERCADR  (25*5*19) // размер суперкадра GPS в 32-разрядных словах
#define estk_glncode_DIMSUPERCADR  (5*15*7)  // размер суперкадра ГЛОНАСС в 32-разрядных словах

#define estkEARTHDLT         100000.         // расстояние от поверхности Земли, через которое не проходит сигнал
#define estkGPSZONE          3000000.        // параметры диаграммы направленности АФУ GPS, метры
#define estkGLNZONE          2000000.        // параметры диаграммы направленности АФУ ГЛОНАСС, метры

#define estkGLN_MIN_LITER    -7
#define estkGLN_MAX_LITER     6

#define  one_div_2__5    (1./(32.))
#define  one_div_2__9    (1./(512.))
#define  one_div_2__10   (1./(1024.))
#define  one_div_2__11   (1./(1024.*2))
#define  one_div_2__14   (1./(1024.*16.))
#define  one_div_2__15   (1./(1024.*32.))
#define  one_div_2__16   (1./(1024.*64.))
#define  one_div_2__18   (1./(1024.*256.))
#define  one_div_2__19   (1./(1024.*512.))
#define  one_div_2__20   (1./(1024.*1024.))
#define  one_div_2__21   (1./(1024.*1024.*2.))
#define  one_div_2__24   (1./(1024.*1024.*16.))
#define  one_div_2__27   (1./(1024.*1024.*128.))
#define  one_div_2__29   (1./(1024.*1024.*512.))
#define  one_div_2__30   (1./(1024.*1024.*1024.))
#define  one_div_2__31   (1./(1024.*1024.*1024.*2.))
#define  one_div_2__33   (1./(1024.*1024.*1024.*8.))
#define  one_div_2__38   (1./(1024.*1024.*1024.*256.))
#define  one_div_2__40   (1./(1024.*1024.*1024.*1024.))
#define  one_div_2__41   (1./(1024.*1024.*1024.*1024.*2.))
#define  one_div_2__43   (1./(1024.*1024.*1024.*1024.*8.))
#define  one_div_2__50   (1./(1024.*1024.*1024.*1024.*1024.))
#define  one_div_2__55   (1./(1024.*1024.*1024.*1024.*1024.*32.))
#define  pi_div_2__20    (M_PI/(1024.*1024.))
#define  pi_div_2__15    (M_PI/(1024.*32.))
#define  pi_div_2__19    (M_PI/(1024.*512.))
#define  pi_div_2__23    (M_PI/(1024.*1024.*8.))
#define  pi_div_2__31    (M_PI/(1024.*1024.*1024*2.))
#define  pi_div_2__38    (M_PI/(1024.*1024.*1024*256.))
#define  pi_div_2__43    (M_PI/(1024.*1024.*1024*1024.*8.))
#define  pi_0_3          (M_PI*0.3)
#define  pow_2__11       (1024.*2.)
#define  pow_2__14       (1024.*16.)
#define  pow_2__16       (1024.*64.)

#define tleMINUTES_PER_DAY     1440.
#define tleDEGREES_TO_RADIANS  (M_PI/180.)
#define tleRADIANS_TO_DEGREES  (180./M_PI)
#define tleMU_EARTH            (EGM96_MU_EARTH*10e-09)     // км^3/с^2
#define tleEARTHRADIUS         6378.135                    // Радиус Земли в км (wgs-72)
#define tleSO                  78.0
#define tleQO                  120.0
#define tleS                   (tleSO/tleEARTHRADIUS + 1.)
#define tleQOMS2T              (pow(fabs(((tleQO-tleSO)/tleEARTHRADIUS)),4.))
#define tleXJ2                 1.082616e-3
#define tleXJ3                 -2.53881e-6
#define tleXJ4                 -1.65597e-6
#define tleXKE                 7.43669161331734132e-2      //(G*M)^(1/2)*(er/min)^(3/2) where G =Newton's grav const, M = earth mass
#define tleZES                 0.01675
#define tleZEL                 0.05490
#define tleC1SS                2.9864797e-6
#define tleC1L                 4.7968065e-7
#define tleZSINIS              0.39785416
#define tleZCOSIS              0.91744867
#define tleZCOSGS              0.1945905
#define tleZSINGS              -0.98088458
#define tleZNS                 1.19459e-5
#define tleZNL                 1.5835218e-4
#define tleQ32                 2.1460748e-6
#define tleQ33                 2.2123015e-7
#define tleROOT22              1.7891679e-6
#define tleROOT44              7.3636953e-9
#define tleROOT54              2.1765803e-9
#define tleROOT32              3.7393792e-7
#define tleROOT52              1.1428639e-7
#define tleRPTIM               4.37526908801129966e-3
#define tleG22                 5.7686396
#define tleG32                 0.95240898
#define tleG44                 1.8014998
#define tleG52                 1.0508330
#define tleG54                 4.4108898
#define tleFASX2               0.13130908
#define tleFASX4               2.8843198
#define tleFASX6               0.37448087
#define tleCK2                 5.413079e-4
#define tleA3OVK2              (-1.*tleXJ3/tleCK2)
#define tleVKMPERSEC           (tleEARTHRADIUS*tleXKE/60.)
#define tleACCSEC              (0.01)                      //пол. интервала в сек для численного расчета ускорений

#define estkEPSINTEGRA_RK8C              1.0e-9            //Точность интегрирования неявным методом Адамса и Shampine, Gordon (было 1.e-9)
#define estkEPSINTEGRA_SHAMPINE_GORDON   1.0e-9            //Точность интегрирования неявным методом Адамса и Shampine, Gordon (было 1.e-9)
#define estkR_GRAV             1000.                       //Область действия нецентральности поля Земли, тыс. км
#define estkR_ATM              2.                          //Область действия атмосферы Земли, тыс. км
#define estkDLTEPS             1.e-11                      //Значение нуля в расчетах Кеплеровой орбиты

#define estk_max(a,b)                ( ((a)>(b)) ? (a) : (b) )
#define estk_min(a,b)                ( ((a)<(b)) ? (a) : (b) )
#define estk_sign(a,b)               ( ((b)>=0.) ? fabs(a) : - fabs(a))
#define estkMAXNUM_ShampineGordon     500                                    // Интегрирование методом  Shampine, Gordon, максимальное число шагов
#define estkDBL_EPSILON              (1./(1024.*1024.*1024.*1024.*1024.*4.)) // Точность мантиссы
#define estkDBL_EPSILON2             (2.*estkDBL_EPSILON)
#define estkDBL_EPSILON4             (4.*estkDBL_EPSILON)

#define estkMAXNUM_Dop853   100000    // Максимальное число шагов
#define estkUROUND_Dop853   2.3e-16   // (1.e-35...1.) UROUND   SMALLEST NUMBER SATISFYING 1.D0+UROUND>1.D0
#define estkSAFE_Dop853     0.9       // (1.e-4 ...1.) SAFETY FACTOR
#define estkBETA_Dop853     0.        // [0...0.2] BETA FOR STEP CONTROL STABILIZATION
#define estkRTOL_Dop853     1.e-9

//Константы 642-321 JPL Mars Observer Planetary Constants and Models, November 1990
#define estk_MARS_PRIME_MERIDIAN_0_1990    176.868      //Коэффициент для расчета положения меридиана Марса при степени 0, град
#define estk_MARS_PRIME_MERIDIAN_1_1990    350.891983   //Коэффициент для расчета положения меридиана Марса при степени 1, град
#define estk_MARS_ALFA_0_1990              317.681      //Коэффициент для расчета восхождения полюса Марса при степени 0, град
#define estk_MARS_ALFA_1_1990              0.108        //Коэффициент для расчета восхождения полюса Марса при степени 0, град
#define estk_MARS_BETA_0_1990              52.886       //Коэффициент для расчета наклонения полюса Марса при степени 0, град
#define estk_MARS_BETA_1_1990              0.061        //Коэффициент для расчета наклонения полюса Марса при степени 0, град

//Константы D129-47 JPL Mars Pathfinder Project Planetary Constants and Models, December 1995
#define estk_MARS_PRIME_MERIDIAN_0_1995    176.901      //Коэффициент для расчета положения меридиана Марса при степени 0, град
#define estk_MARS_PRIME_MERIDIAN_1_1995    350.891983   //Коэффициент для расчета положения меридиана Марса при степени 1, град
#define estk_MARS_ALFA_0_1995              317.681      //Коэффициент для расчета восхождения полюса Марса при степени 0, град
#define estk_MARS_ALFA_1_1995              0.108        //Коэффициент для расчета восхождения полюса Марса при степени 0, град
#define estk_MARS_BETA_0_1995              52.866       //Коэффициент для расчета наклонения полюса Марса при степени 0, град
#define estk_MARS_BETA_1_1995              0.061        //Коэффициент для расчета наклонения полюса Марса при степени 0, град

//Константы 343B-2006-004 JPL Interoffice Memorandum August 15, 2006
#define estk_MARS_PRIME_MERIDIAN_0_2006    176.630      //Коэффициент для расчета положения меридиана Марса при степени 0, град
#define estk_MARS_PRIME_MERIDIAN_1_2006    350.89198226 //Коэффициент для расчета положения меридиана Марса при степени 1, град
#define estk_MARS_ALFA_0_2006              317.68143    //Коэффициент для расчета восхождения полюса Марса при степени 0, град
#define estk_MARS_ALFA_1_2006              0.1061       //Коэффициент для расчета восхождения полюса Марса при степени 0, град
#define estk_MARS_BETA_0_2006              52.8865      //Коэффициент для расчета наклонения полюса Марса при степени 0, град
#define estk_MARS_BETA_1_2006              0.0609       //Коэффициент для расчета наклонения полюса Марса при степени 0, град
        
#define estkGetMatrixToWGS84     estkGetMatrixJ2000ToGRH                                                       // Сохранение интерфейса
#define estkGetMatrixToJ2000     estkGetMatrixGRHToJ2000                                                       // Сохранение интерфейса
#define estkJ2000ToWGS84         estkJ2000ToGRH                                                                // Сохранение интерфейса
#define estkWGS84ToJ2000         estkGRHToJ2000                                                                // Сохранение интерфейса
#define estkWGS84                estkGRH                                                                       // Сохранение интерфейса

#define estkCopyDate(dst,src)  memcpy(dst,src,sizeof(estkGregorianDate))
#define estkCopySV(dst,src)    memcpy(dst,src,sizeof(estkSV))

#define estkKAMA_DIMSTATION    33       //Количество пунктов станции КАМА
#define estkKAMA_NONE          999999

#define estk_FREGAT_TAKT_BZVM    0.032768         //один такт БЦВК РБ Фрегат в секундах


enum {estkOk, estkError };                                                                   // Код возвратов функций
enum {iau2000a,iau2000b,iau1980,iauMars1990,iauMars1995,iauMars2006};                        // тип модели вращения Земли и Марса
enum {iauNONE,iauI,iauP};                                                                    // параметр записи таблицы FINALS
enum {estkPZ90,estkPZ90_2,estkEGM96,estkEGM2008,estkGMT2,estkJGM1,estkJGM2,estkJGM3,         // тип модели гравитационного поля Земли
      estkMarsBALMINO,estkMarsGMM2B,estkMars2001K,estkMars50C,estkMars8};                    // тип модели гравитационного поля Марса
enum {estkRUKU4,estkRK8C,estkSHAMPINE_GORDON,estkDOP853};                                    // метод интегрирования
enum {estkJ2000,estkGRH,estkTEME};                                                           // системы координат
enum {estk6param,estk42param};                                                               // количество уравнений интегрирования
enum {estkGLONASS,estkGPS,estkUNIVERSAL};
enum {estkPC,estkTMS320C33,estkTMS320C6727};                                                 // типы процессоров
enum {estkATM1977,estkATM1981,estkATM1990,estkATM2001,estkATM2005,estkATM_MSISE1990,estkATM_MSISE2000};  // модель атмосферы
enum {atmDay, atmHour};                                                                      // среднесуточный индекс, 3-х часовой индекс
enum {yumaKIAM,yumaNAVIS,yumaSPIRENT,formatMCC};                                             // Типы формата файлов альманахов
enum {_estk_msise_AP_DAILY,_estk_msise_AP_7};
enum {estkMOONSUN,estkDE403,estkDE405,estkDE414,estkDE421,estkDE422,estkDE423};
typedef enum {estkSVDZ,estkGAUSS} estk_INV_M;                                                // Метод обращения матрицы
enum {estkNorth,estkSouth,estkWest,estkEast};
enum {
  estk_INIT                  ,    // Starting step
  estk_DONE                  ,    // Successful integration step
  estk_ACCURACY_NOT_ACHIEVED ,    // Too stringent accuracy requirements
  estk_TOO_MANY_STEPS        ,    // Too many steps required
  estk_STIFF                 ,    // Suspect of stiff differential equation
  estk_INVALID_PARAMS             // Invalid input
}; // Коды интегратора Shampine, Gordon



//Константы для разбора файлов формата RINEX
enum {rnxGlonass,rnxGPS,rnxMIXED,rnxS,rnxT};
enum {rnxL1,rnxL2,rnxC1,rnxP1,rnxP2,rnxD1,rnxD2,rnxT1,rnxT2,rnxS1,rnxS2};
enum {rnxtGPS,rnxtUTC};
enum {rnxRINEX_VERSION_TYPE,rnxPGM_RUNBY_DATE,rnxMARKER_NAME,rnxMARKER_NUMBER,rnxOBSERVER_AGENCY,rnxREC_TYPE_VERS,rnxANT_TYPE,
      rnxAPPROX_POSITION_XYZ,rnxANTENNA_DELTA,rnxWAVELENGTH_FACT,rnxTYPES_OBSERV,rnxINTERVAL,rnxTIME_FIRST,rnxTIME_LAST,rnxRCV,
      rnxLeap,rnxOFSATELLITES,rnxPRNOFOBS,rnxCORR,rnxALPHA,rnxBETA,rnxDELTAUTC,rnxEND_OF_HEADER};

//Для ежегодника JPL jplEM_Bary барицентр (Земля + Луна) в геоцентре; jplMoon - Луна в геоцентре
enum{jplMercury,jplVenus,jplEarth,jplMars,jplJupiter,jplSaturn,jplUranus,jplNeptune,jplPluto,jplMoon,jplSun,jplSS_Bary,jplEM_Bary,jplNutations,jplLibrationS,jplEmbary};
enum {estk_KAMA_H,estk_KAMA_A};
enum {estkMeas_R,estkMeas_V,estkMeas_AZ,estkMeas_GM};

typedef struct{ INT d;    DBL  t;} estkGregorianDate;   // Григорианская дата (YYYYMMDD и  время в секундах внутри суток [0,86400.))
typedef struct{ INT mjd;  DBL  t;} estkJulianDate;      // Юлианская дата (полная юлианская - 240000.5 и  время в секундах внутри суток [0,86400.))
typedef struct{ INT week; DBL  t;} estkGPSDate;         // Дата GPS (полноценная неделя и время в секундах внутри недели [0,604800.)) отсчитывается в TAI ч 6 января 1980 года
typedef struct{ INT d;    DBL  t;} estkGLNDate;         // Дата ГЛОНАСС

typedef struct{ DBL x,y,z,vx,vy,vz,ax,ay,az; } estkSV; // 9-мерный вектор состояния КА (кинематические параметры)

typedef struct{estkGregorianDate UTC; estkSV sv; INT type; DBL balcoef; DBL sunwind; INT orbit;} estkNU; //Начальные условия

typedef struct{
  INT  N;      // номер спутника в группировке
  INT  H;     // номер несущей частоты [0-31]
  DBL  lmb;    // долгота восходящего узла орбиты внутри суток NA
  DBL  t;      // время прохождения узла внутри NA в сек [0,44100]
  DBL  dI;     // Поправка к среднему наклонению в 63 градуса
  DBL  dT;     // Поправка к среднему значению периода 43200 с
  DBL  dTdot;  // Скорость измерения периода
  DBL  E;      // Эксцентриситет
  DBL  W;      // Аргумент перигея
  INT  health; // estkOk, estkError
  DBL  TauN;   // Грубое значение сдвига шкалы времени НКА
  INT  day;    // текущие сутки yyyymmdd
  INT  NA;     // номер текущих суток
  INT  M;      // 0 - ГЛОНАСС, 1 - ГЛОНАСС - М
} estkGLNAlmanac;  // Структура альманаха ГЛОНАСС

typedef struct{
  INT         N; // номер спутника в группировке
  DBL         e; // Эксцентриситет
  DBL       Toa; // Эпоха [сек]
  DBL         i; // Наклонение
  DBL  OMEGADOT; // Скорость правого восх. узла пл. орб.
  DBL       A12; // Квадратный корень полуоси
  DBL    OMEGA0; // Долг. восх. узла пл. орбиты к нач.
  DBL         w; // Аргумент перигея
  DBL        M0; // Средняя аномалия к нач. сист. времени
  DBL       af0; // коэффициент полинома ухода времени НКА
  DBL       af1; // коэффициент полинома ухода времени НКА
  INT    health; // estkOk, estkError
  INT      week; //Полноценная неделя, т.е. > 1024
} estkGPSAlmanac;  // Структура альманаха GPS

typedef struct{
   INT              health;  // estkOk,estkError
   INT                   N;  // номер НКА
   INT               Liter;  // литер НКА [0-31]
   estkGLNDate       epoch;  // дата привязки эфемеридных данных
   DBL                   x;  // координата X НКА ПЗ-90 км (27разр)
   DBL                   y;  // координата Y НКА ПЗ-90 км
   DBL                   z;  // координата Z НКА ПЗ-90 км
   DBL                  vx;  // скорость НКА ПЗ-90 км/с
   DBL                  vy;  // скорость НКА ПЗ-90 км/с
   DBL                  vz;  // скорость НКА ПЗ-90 км/с
   DBL                  ax;  // ускорение от Луны и Солнца ПЗ-90 км/с^2
   DBL                  ay;  // ускорение от Луны и Солнца ПЗ-90 км/с^2
   DBL                  az;  // ускорение от Луны и Солнца ПЗ-90 км/с^2
   DBL              GammaN;  // относительное отклонение прогноза несущей частоты
   DBL                TauN;  // сдвиг шкалы спутника относительно шкалы ГЛОНАСС
   DBL                TauC;  // Поправка к шкале времени системы ГЛОНАСС (ТГЛ) относительно UTC(SU). ПОправка TauC дана на начало суток
}estkGLNEphemeris;           // Структура эфемерид ГЛОНАСС


typedef struct{
   INT          health;  // estkOk, estkError
   INT               N;   // номер НКА
   estkGPSDate       T;
   DBL             TGD;   // Поправка к част.-врем. корр. для L1
   DBL             AF0;   // Полимиальные коэффициенты для
   DBL             AF1;   // коррекции
   DBL             AF2;   // времени
   DBL              DN;   // Поправка к среднему движению
   DBL              M0;   // Средняя аномалия к нач. сист. времени
   DBL              E0;   // Эксцентриситет
   DBL             A12;   // Квадратный корень полуоси
   DBL            OM_0;   // Долг. восх. узла пл. орбиты к нач. недели
   DBL              I0;   // Наклонение к начальному системному времени
   DBL               W;   // Поправка к широте
   DBL             ODT;   // Скорость правого восх. узла пл. орб.
   DBL            IDOT;   // Скорость изменения наклонения
   DBL             CRS;   // Амплитуда sin гарм. коррекции к рад. орб.
   DBL             CRC;   // Амплитуда cos гарм. коррекции к рад. орб.
   DBL             CIS;   // Амплитуда sin гарм. коррекции к наклон.
   DBL             CIC;   // Амплитуда cos гарм. коррекции к наклон.
   DBL             CUS;   // Амплитуда sin гарм. коррекции к широте
   DBL             CUC;   // Амплитуда cos гарм. коррекции к широте
}estkGPSEphemeris;           // Структура эфемерид GPS

//GPS    : Tutc = Tgps -  (A0+A1*(Toe-Tot))-leap_sec;      Tutc = Tsv - af0  -  af1  *(Tsv-Toc) - ... -  A0  - ... - leap_sec
//GLONASS: Tutc = Tgln + TauC - 3h;                        Tutc = Tsv + TauN - GammaN*(Tsv-Tb)        + TauC
//         TauGPS=(A0+A1*(NA-Tot))-TauC;
typedef struct{
   DBL              A0;  // Полиномиальная константа [с]
   DBL              A1;  // Полиномиальная константа [с/с]
   INT            dtLS;  // Целочисленный текущий сдвиг шкалы времени GPS относительно UTC
   estkGPSDate       T;  // Время (WNt tot) , к которому относится поправка (WNt tot)
   estkGPSDate      TF;  // Время (WNLSF (DN-1)*86400), к которому относится поправка dtLSF
   INT           dtLSF;  // Целочисленный будущий сдвиг шкалы времени GPS относительно UTC
}estkGPSClock;           // Параметры коррекции времени UTC

typedef struct{
  INT               day;    // сутки yyyymmdd UTCSU, на которые расчитаны параметры
  DBL               TauC;   // Поправка к шкале времени системы ГЛОНАСС (ТГЛ) относительно UTC(SU). ПОправка TauC дана на начало суток с номером NA
  DBL               TauGPS; // Только в ГЛОНАСС-М, TGPS-TГЛ = dT + TauGPS, dT - целое, дается в нав. сообщении GPS
  DBL               B1;     // Только в ГЛОНАСС-М, UT1-UTC(SU) = B1 + B2*(NT-NA)
  DBL               B2;     // Только в ГЛОНАСС-М, UT1-UTC(SU) = B1 + B2*(NT-NA)
  INT               KP;     // Только в ГЛОНАСС-М, 00 - в конце квартала коррекции не будет, 01 - коррекция +1, 11 - коррекция -1, 10 - решение не принято (может быть в течение 1-го месяца)
}estkGLNClock;


typedef struct{ INT word[4]; }estkGLNCompactClock;                // Параметры коррекции времени GPS
//  estkGLNCompactClock
//  TauC      [0]  0..31
//  TauGPS    [1] 10..31
//  B2        [1]  0..9
//  B1        [2]  0..10
//  dd        [2] 11..15
//  mm        [2] 16..19
//  yyyy      [2] 20..30
//  KP        [3]  0..1

typedef struct{ INT word[4]; }estkGPSCompactClock;                // Параметры коррекции времени GPS
//  estkGPSCompactClock
//  A0        [0]  0..31  // Полиномиальная константа [с]
//  A1        [1]  0..23  // Полиномиальная константа [с/с]
//  tot       [1] 24..31  // Время (WNt tot) , к которому относится поправка (WNt tot)
//  WNt       [2]  0..11
//  WNLSF     [2] 12..23
//  dtLS      [2] 24..28
//  DN        [2] 29..31
//  dtLSF     [3]  0..4

typedef struct{
   DBL a[4];
   DBL b[4];
}estkGPSION;                 // Параметры коррекции ионосферы
typedef struct{ INT word[2];  }estkCompactGPSION;      // Параметры коррекции ионосферы
//  estkGPSCompactION
//  a0        [0]  0..7
//  a1        [0]  8..15
//  a2        [0]  16..23
//  a3        [0]  24..31
//  b0        [1]  0..7
//  b1        [1]  8..15
//  b2        [1]  16..23
//  b3        [1]  24..31

typedef struct{
  INT                 N;   // Номер НКА
  INT                 L;   // Литер НКА [0-31] (для GPS-номер)
  DBL                 E;   // Эксцентриситет
  DBL              cosI;   // Наклонение
  DBL              sinI;
  DBL               ODT;   // Скорость правого восх. узла пл. орб.
  DBL               A12;   // Квадратный корень полуоси
  DBL               OM0;   // Долг. восх. узла пл. орбиты к нач.
  DBL                 W;   // Аргумент перигея
  DBL                M0;   // Средняя аномалия к нач. сист. времени
  INT            health;   // estkOk - альманах годен
  estkGregorianDate UTC;   // эпоха
} estkUniversalAlmanac;    //Структура Универсального альманаха

typedef struct{
 DBL            A;        //полуось, м
 DBL            I;        //наклонение
 DBL            E;        //эксцентриситет
 DBL            U;        //долгота восходящего узла плоскости орбиты [-pi,pi]
 DBL            W;        //аргумент перицентра [-pi,pi]
 DBL            M;        //Средняя аномалия к нач. сист. времени [-pi,pi]
 estkGregorianDate UTC;   //время прохождения перицентра
 DBL            n;        //Среднее движение
 DBL            Tper;     //Время до прохождения перицентра, с
 DBL            Tapo;     //Время до прохождения апоцентра, с
 DBL            tU;       //Время до прохождения восходящего узла плоскости орбиты
 DBL            T;        //Период, с
 DBL            ODT;      //Скорость правого восх. узла пл. орб. рад/с
 DBL            truanom;  //Истинная аномалия [-pi,pi]
 DBL            argLat;   // аргумент широты [-pi,pi]
 DBL            Rpi;      // м
 DBL            Ralfa;    // м
 DBL            Hpi;      //Высота перицентра над эллипсоидом, м
 DBL            Halfa;    //Высота апоцентра над эллипсоидом, м
 DBL            h;        //Высота, м
 DBL            fi;       //Широта, [-pi/2, pi/2]
 DBL            lamda;    //Долгота, [-pi,pi]
 DBL            v_in[3];  //Вектор асимптотической скорости подлетной траектории (асимптоты)
 DBL            v_out[3]; //Вектор асимптотической скорости отлетной траектории (асимптоты)
 DBL            mvinf;    //Модуль асимптотической скорости, м/с
 DBL            delta_in; //склонение подлетной траектории , рад
 DBL            alfa_in;  //прямое восхождение подлетной траектории  рад
 DBL            delta_out;//склонение отлетной траектории , рад
 DBL            alfa_out; //прямое восхождение отлетной траектории  рад
 DBL            hi;       //Интеграл энергии
}estkKepler;              //Кеплеровы элементы орбиты

//ТАБЛИЦЫ***********************************************************************
typedef struct{ INT year,month; DBL jddate,TAIUTC,dMJD,coef;} estkTableTAIUTCRecord; //Запись таблицы TAIUTC
typedef struct{ INT yy,mm,dd; DBL mjd; INT IP1; DBL xp,errxp,yp,erryp;
                INT IP2;DBL UT1minusUTC,errUT1minusUTC,LOD,errLOD;
                INT IP3;DBL dPSI,errDPSI,dEPSILON,errdEPSILON,bxp,byp,bUT1minusUTC,bdPSI,bdEPSILON;
                                                               }estkTableFINALSRecord;  //Запить таблиц FINALS
typedef struct{  estkTableFINALSRecord *rec;  INT dim;  INT len; }estkTableFINALS;      //таблица http://maia.usno.navy.mil/ser7/finals2000A.data или finals.all
typedef struct{  estkTableTAIUTCRecord *rec;  INT dim;  INT len; }estkTableTAIUTC;      //таблица http://maia.usno.navy.mil/ser7/tai-utc.dat

typedef struct{
  DBL *C;               //ненормированные коэффициенты
  DBL *S;               //ненормированные коэффициенты
  DBL nC20;             //нормированный коэффициент C20
  INT N;                //порядок и степень разложения
  DBL mu;               //Гравитационная постоянная MU, [м^3/с^2]
  DBL r;                //экваториальный радиус, м
  DBL cr;               //сжатие
  INT planet;           //планета jplEarth, jplMars и т.д.
  INT type;             //тип модели, от нее зависят константы, которые мы зашьем в mu и re
  INT mem;              //память под коэффициенты гравитационного поля
}estkPlanetField;      //Гравитационное поле

typedef struct {
  CHR   label[3][84];
  CHR   constName[400][6];
  DBL   timeData[3] _ESTK_PACK;
  INT   numConst;
  DBL   AU;
  DBL   EMRAT;
  INT   coeffPtr[12][3];
  INT   DENUM;                //номер ежегодника
  INT   libratPtr[3];
}estkJPLDEHeader;

typedef struct{
  estkJPLDEHeader header; //Заголовок
  DBL hdata[400];         //астрономические данные
  DBL jdBegin;            //начало ежегодника
  DBL jdEnd;              //конец  ежегодника
  DBL span;               //дискретность ежегодника
  INT array_size;         //количество коэффициентов одной записи
  INT dim;                //размер
  INT len;                //память, которую запросили
  INT n[13];              //Number of coeff's
  INT g[13];              // Granules in current record
  DBL *data;              //разложения Чебышова
  DBL muMoon;             // MU Луны     тыс.км.^3/тыс.сек.^2
  DBL muSun;              // MU Солнца   тыс.км.^3/тыс.сек.^2
  DBL muMercury;          // MU Меркурия тыс.км.^3/тыс.сек.^2
  DBL muVenus;            // MU Венеры   тыс.км.^3/тыс.сек.^2
  DBL muEarth;            // MU Земли    тыс.км.^3/тыс.сек.^2
  DBL muMars;             // MU Марса    тыс.км.^3/тыс.сек.^2
  DBL muJupiter;          // MU Юпитера  тыс.км.^3/тыс.сек.^2
  DBL muSaturn;           // MU Сатурна  тыс.км.^3/тыс.сек.^2
  DBL muUranus;           // MU Урана    тыс.км.^3/тыс.сек.^2
  DBL muNeptune;          // MU Нептуна  тыс.км.^3/тыс.сек.^2
  DBL muPluto;            // MU Плутона  тыс.км.^3/тыс.сек.^2
  DBL rMoon;              // Радиус Луны     тыс.км.
  DBL rSun;               // Радиус Солнца   тыс.км.
  DBL rMercury;           // Радиус Меркурия тыс.км.
  DBL rVenus;             // Радиус Венеры   тыс.км.
  DBL rEarth;             // Радиус Земли    тыс.км.
  DBL rMars;              // Радиус Марса    тыс.км.
  DBL rJupiter;           // Радиус Юпитера  тыс.км.
  DBL rSaturn;            // Радиус Сатурна  тыс.км.
  DBL rUranus;            // Радиус Урана    тыс.км.
  DBL rNeptune;           // Радиус Нептуна  тыс.км.
  DBL rPluto;             // Радиус Плутона  тыс.км.
  DBL au;                 // Астрономическая единица, км
  DBL emrat; 	           // Отношение масс Земля/Луна
}estkJPLDETable;             //Структура ежегодника JPL

//Структура Ежегодника в ИПМ им. М.В. Келдыша, сделан из ежегодника JPL, только с другими степенями разложения
typedef struct{ DBL ax[6];  DBL ay[6];  DBL az[6];  } ipmXYZ6;
typedef struct{ DBL ax[8];  DBL ay[8];  DBL az[8];  } ipmXYZ8;
typedef struct{ DBL ax[9];  DBL ay[9];  DBL az[9];  } ipmXYZ9;
typedef struct{ DBL ax[10]; DBL ay[10]; DBL az[10]; } ipmXYZ10;
typedef struct{ DBL ax[12]; DBL ay[12]; DBL az[12]; } ipmXYZ12;
typedef struct{ DBL ax[15]; DBL ay[15]; DBL az[15]; } ipmXYZ15;

typedef struct{  ipmXYZ12 xyz[4]; } ipmMERCURY;
typedef struct{  ipmXYZ12 xyz[1]; } ipmVENUS;
typedef struct{  ipmXYZ15 xyz[2]; } ipmEMBARY;
typedef struct{  ipmXYZ10 xyz[1]; } ipmMARS;
typedef struct{  ipmXYZ9  xyz[1]; } ipmJUPITER;
typedef struct{  ipmXYZ8  xyz[1]; } ipmSATURN;
typedef struct{  ipmXYZ8  xyz[1]; } ipmURANUS;
typedef struct{  ipmXYZ6  xyz[1]; } ipmNEPTUNE;
typedef struct{  ipmXYZ6  xyz[1]; } ipmPLUTO;
typedef struct{  ipmXYZ12 xyz[8]; } ipmMOON;      //Луна в Геоцентре
typedef struct{  ipmXYZ15 xyz[1]; } ipmSUN;

typedef struct{
    DBL      num;
    DBL      delt;
    ipmMERCURY  Mercury;
    ipmVENUS    Venus;
    ipmEMBARY   Embary;
    ipmMARS     Mars;
    ipmJUPITER  Jupiter;
    ipmSATURN   Saturn;
    ipmURANUS   Uranus;
    ipmNEPTUNE  Neptune;
    ipmPLUTO    Pluto;
    ipmMOON     Moon;
    ipmSUN      Sun;
} estkIPMDETableRecord;

typedef struct{
  estkIPMDETableRecord *rec;
  INT                    dim;
  INT                    len;
  DBL            interval;
} estkIPMDETable;

//Структура таблицы коэффициентов солнечной активности

typedef struct{
  estkGregorianDate  UTC;   // Дата записи
  INT                health;// estkOk - есть запись, estkError - нет записи
  DBL                F10_7; // Индекс солнечной активности, равный плотности потока радиоизлучения Солнца на волне длиной 10.7 см, 10^-22Вт/(м^2Гц)
  DBL                F81;   // Средне-взвешенное за 81 сутки значение индекса F10_7 , 10^-22Вт/(м^2Гц)
  DBL                Kp;    // Квазилогарифмический, планетарный среднесуточный индекс геомагнитной активности
}estkSOLARTableRecord;

typedef struct{
  estkSOLARTableRecord *rec;
  INT                  dim;  // Количество записей
  INT                  len;  // Память под таблицу
  estkGregorianDate    UTC0; // Дата первой записи
} estkSOLARTable;


//ЗАВЕРШЕНИЕ ОПИСАНИЯ ТАБЛИЦ***********************************************************************

//RINEX***********************************************************************
typedef struct{
  INT            n;                       //Номер НКА
  estkGregorianDate   date_epoch;         //Эпоха UTC
  DBL                 TauN;
  DBL                 GammaN;
  INT                 tk;
  DBL                 x;
  DBL                 vx;
  DBL                 ax;
  DBL                 y;
  DBL                 vy;
  DBL                 ay;
  DBL                 z;
  DBL                 vz;
  DBL                 az;
  INT                 health;             // estkOk estkError
  INT                 Liter;              // [0-31]
  INT                 E;
} estk_rnx_EphemerisGLN;                  //RINEX эфемерида ГЛОНАСС

typedef struct{
  INT                   headerflag[23];
  DBL                   ver;              // Версия формата RINEX
  INT                   system;           // Тип системы
  CHR                   Pgm[21];          // Название программы-создателя
  CHR                   RunBy[21];        // Кем записан файл
  CHR                   Date[21];         // Дата создания файла
  estkGregorianDate     date_ref;         // Дата, к которой относится TauC
  DBL                   TauC;             // Поправка к времени ГЛОНАСС относительно UTC
  INT                   Leap;
  estk_rnx_EphemerisGLN *Ephemeris;       // Эфемериды
  INT                   len;              // Количество эфемерид
  INT                   size;             // Память
} estk_rnx_gln;                           // Файл RINEX эфемерид ГЛОНАСС

typedef struct{
  INT                   n;                //Номер НКА
  estkGregorianDate     date_toc;         //Эпоха TOC
  DBL                   AF0;
  DBL                   AF1;
  DBL                   AF2;
  INT                   IODE;
  DBL                   crs;
  DBL                   Deltan;
  DBL                   M0;
  DBL                   cuc;
  DBL                   e;
  DBL                   cus;
  DBL                   sqrtA;
  INT                   toe;
  DBL                   cic;
  DBL                   OM0;
  DBL                   cis;
  DBL                   i0;
  DBL                   crc;
  DBL                   w;
  DBL                   OMDOT;
  DBL                   IDOT;
  INT                   CodeL2;
  INT                   week;
  INT                   L2flag;
  INT                   accuracy;
  INT                   health;    // estkOk, estkError
  DBL                   TGD;
  INT                   IODC;
  INT                   TransmTime;
  INT                   FitInterval;
} estk_rnx_EphemerisGPS;     //RINEX эфемерида GPS

typedef struct{

  INT                   headerflag[23];
  DBL                   ver;              // Версия формата RINEX
  INT                   system;           // Тип системы
  CHR                   Pgm[21];          // Название программы-создателя
  CHR                   RunBy[21];        // Кем записан файл
  CHR                   Date[21];         // Дата создания файла
  DBL                   a[4];             // Ионосферные коэффициенты алафа
  DBL                   b[4];             // Ионосферные коэффициенты бетта
  DBL                   A0;
  DBL                   A1;
  INT                   WNt;
  INT                   tot;
  INT                   Leap;
  estk_rnx_EphemerisGPS *Ephemeris;       // Эфемериды
  INT                   len;              // Количество эфемерид
  INT                   size;             // Память
} estk_rnx_gps;                           // Файл RINEX эфемерид GPS

typedef struct{
  DBL    m;              //Измерение
  INT    lli;
  INT    strength;
  INT    health;         //Достоверность измерения estkOk или estkError
} estk_rnx_onemeas;

typedef struct{
  INT              n;            // номер НКА
  CHR              type;         // система rnxGlonass или rnxGPS
  estk_rnx_onemeas m[11];
} estk_rnx_MeasRecord;

typedef struct{
  estkGregorianDate   date;
  INT                 EpochFlag;
  INT                 dim;
  estk_rnx_MeasRecord m[rnxMAXCHNL];
} estk_rnx_Meas;

typedef struct{

  INT                  headerflag[23];
  DBL                  ver;                   // Версия формата RINEX
  INT                  system;                // Тип системы
  CHR                  Pgm[21];               // Название программы-создателя
  CHR                  RunBy[21];             // Кем записан файл
  CHR                  Date[21];              // Дата создания файла
  CHR                  MarkerName[61];        // Уникальное имя антенны
  CHR                  MarkerNumber[21];      // Уникальный номер антенны
  CHR                  Observer[21];          // Наблюдатель
  CHR                  Agency[41];            // Организация
  CHR                  RecNum[21];            // Номер приемника
  CHR                  RecType[21];           // Тип приемника
  CHR                  RecVer[21];            // Версия приемника
  CHR                  AntNum[21];            // Номер антены
  CHR                  AntType[21];           // Тип антены
  DBL                  x,y,z;                 // Положение приемника
  DBL                  h,e,n;                 // Геометрия антенны
  INT                  wfL1,wfL2;
  INT                  DimMeas;               // Количество типов измерений
  INT                  TypeMeas[11];
  DBL                  Interval;              // Дискретность измерений
  estkGregorianDate    date_first;            // Дата начала измерений
  estkGregorianDate    date_last;             // Дата конца измерений
  INT                  TypeTime;              // Тип времени привязки измерений GPS или UTC
  INT                  rcv;
  INT                  Leap;
  INT                  DimOfSat;

  estk_rnx_Meas        *meas;                 // Одновременные измерения
  INT                  len;                   // Количество одновременных измерений
  INT                  size;                  // Память
} estk_rnx_obs;                               // Файл измерений RINEX

typedef struct{ UNT word[14]; } estkGPSCompactEphemeris; //Компактная эфемерида GPS
typedef struct{ UNT word[10]; } estkGLNCompactEphemeris; //Компактная эфемерида ГЛОНАСС

typedef struct{ UNT word[6]; } estkGLNCompactAlmanac; //Компактный альманах ГЛОНАСС
//  GLNCompactAlmanac
//  C         [0]  0..0   // 0 - НКА непригоден, 1 - НКА пригоден
//  E         [0]  1..15  // Эксцентриситет
//  W         [0] 16..31  // Аргумент перигея
//  yyyy(day) [1]  0..10  // текущие сутки yyyymmdd
//  lmb       [1] 11..31  // долгота восходящего узла орбиты внутри суток NA
//  TauN      [2]  0..9   // Грубое значение сдвига шкалы времени НКА
//  dT        [2] 10..31  // Поправка к среднему значению периода 43200 с
//  dTdot     [3]  0..6   // Скорость измерения периода
//  mm(day)   [3]  7..10  // текущие сутки yyyymmdd
//  dI        [3] 11..28  // Поправка к среднему наклонению в 63 градуса
//  dd(day)   [4]  0..4   // текущие сутки yyyymmdd
//  H         [4]  5..9   // номер несущей частоты [0-31]
//  N         [4] 10..14  // номер спутника в группировке
//  t         [5] 0..20   // время прохождения узла внутри NA в сек [0,44100]

typedef struct{ UNT word[7]; } estkGPSCompactAlmanac; //Компактный альманах GPS
//  GPSCompactAlmanac
//  Toa       [0] 0..7     // Эпоха [сек]
//  A12       [0] 8..31    // Квадратный корень полуоси
//  di        [1] 0..15    // Поправка к наклонению в 54 град
//  e         [1] 16..31   // Эксцентриситет
//  OMEGADOT  [2] 0..15    // Скорость правого восх. узла пл. орб.
//  af0       [2] 16..26   // коэффициент полинома ухода времени НКА
//  N-1       [2] 27..31   // N - номер спутника в группировке
//  week      [3] 0..11    // Полноценная неделя, т.е. > 1024
//  health    [3] 12..12   // 0 - НКА непригоден, 1 - НКА пригоден
//  af1       [3] 13..23   // коэффициент полинома ухода времени НКА
//  OMEGA0    [4] 0..23    // Долг. восх. узла пл. орбиты к нач.
//  w         [5] 0..23    // Аргумент перигея
//  M0        [6] 0..23    // Средняя аномалия к нач. сист. времени


//ЗАВЕРШЕНИЕ ОПИСАНИЯ RINEX***********************************************************************

//Описание TLE
typedef struct{
  INT N;                // line1 03-07     Номер спутника
  INT year;             // line1 10-11     Год
  INT launch;           // line1 12-14     International Designator (Launch number of the year)
  CHR piece[4];         // line1 15-17     International Designator (Piece of launch)
  INT epoch_year;       // line1 19-20     Год Эпохи
  DBL epoch_day;        // line1 21-32     День эпохи (юлианский внутри года)
  DBL mean_mot_1st_der; // line1 34-43    First  Time Derivative of the Mean Motion or Ballistic Coefficient (Depending on ephemeris type)
  DBL mean_mot_2nd_der; // line1 45-52    Second Time Derivative of Mean Motion (decimal point assumed; blank if N/A)
  DBL iexp;             // line1 51-52
  DBL bstar_drag;       // line1 54-61    BSTAR drag term if GP4 general perturbation theory was used.Otherwise, radiation pressure coefficient.  (Decimalpoint assumed)
  DBL ibexp;            // line1 60-61
  INT element_type;     // line1 63-63    Ephemeris type
  INT element_num;      // line1 65-68    Element number
  DBL I;                // line2 09-16    Наклонение
  DBL OMEGA0;           // line2 18-25    Долг. восх. узла пл. орбиты
  DBL E;                // line2 27-33    Эксцентриситет
  DBL w;                // line2 35-42    Аргумент перигея
  DBL M0;               // line2 44-51    Средняя аномалия
  DBL n;                // line2 53-63    Среднее движение
  INT rev_at_epoch;     // line2 64-68    Revolution number at epoch [Revs]
}estkDATA_TLE;

typedef struct{DBL aycof,con41,cc1,cc4,cc5,d2,d3,d4,delmo,eta,argpdot,omgcof,sinmao,t2cof,t3cof,t4cof,t5cof,x1mth2,x7thm1,mdot,omegadot,xlcof,xmcof,omegacf,n;} estk_EARTH_TLE;

typedef struct{
  INT irez;
  DBL d2201,d2211,d3210,d3222,d4410,d4422,d5220,d5232,d5421,d5433,dedt,del1,del2,del3,didt,dmdt,dnodt,domdt,e3,ee2,se2,se3,sgh2,sgh3,sgh4,sh2,sh3,si2,
     si3,sl2,sl3,sl4,gsto,xfact,xgh2,xgh3,xgh4,xh2,xh3,xi2,xi3,xl2,xl3,xl4,xlamo,zmol,zmos,atime,xli,xni;
} estk_DEEP_TLE;

typedef struct{
  estkGregorianDate UTC;
  CHR               name[70];
  INT               isimp;
  INT               method;
  estkDATA_TLE      data;
  estk_EARTH_TLE    ne;
  estk_DEEP_TLE     ds;
} estkTLE;

//-------------------------------------------------------------------------------------------------------------------------------------------------
//атмосфера MSISE
typedef struct{
  DBL TMP[150];    //температура
  DBL HE[150];     //HE DENSITY
  DBL O[150];      //O DENSITY
  DBL N2[150];     //N2 DENSITY
  DBL TLB[150];    //TLB
  DBL O2[150];     //O2 DENSITY
  DBL AR[150];     //AR DENSITY
  DBL H[150];      //HYDROGEN DENSITY
  DBL N[150];      //ATOMIC NITROGEN DENSITY
  DBL HOT0[150];   //Anomalous OXYGEN DENSITY
  DBL ps[150];     //S PARAM
  DBL pdl[2][25];  //TURBO
  DBL ptl[4][100]; //TN1(2)
  DBL pma[10][100];//TN2(2)
  DBL ptm[10];     //LOWER BOUNDARY
  DBL pdm[8][10];  //LOWER BOUNDARY
  DBL alf[6];
  DBL alt[6];
} estk_msise_TAB_MSISE;        // таблицы

typedef struct{DBL tn1[5],tn2[4],tn3[5],tgn1[2],tgn2[2],tgn3[2];}                               estk_msise_MES;
typedef struct{DBL plg[4][9],ctloc,stloc,c2tloc,s2tloc,s3tloc,dfa,c3tloc,apdf,apt[2];}          estk_msise_POLY;
typedef struct{DBL gsurf,re;}                                                                   estk_msise_PARMB;
// порядок переменных важен для теста
// tlb,s,za,g0,rl,db28,db04,db16,db32,db40,db01,db14;  //докальные переменные в gts7
// z0,t0,tr12,dd,db48;                                 //Судя по всему, отладочные переменные, нужны ТОЛЬКО для теста в MSISE-90
typedef struct{DBL tlb,s,db04,db16,db28,db32,db40,db48,db01,za,t0,z0,g0,rl,dd,db14,tr12;}       estk_msise_GTS3C;
typedef struct{
	DBL f107a;  // 81 day average of F10.7 flux (centered on doy)
	DBL f107;   // daily F10.7 flux for previous day
  INT    type_ap;
  DBL daily_ap;
	DBL ap[7];
 // Array containing the following magnetic values:
 //   0 : daily AP magnetic index
 //   1 : 3 hr AP index for current time
 //   2 : 3 hr AP index for 3 hrs before current time
 //   3 : 3 hr AP index for 6 hrs before current time
 //   4 : 3 hr AP index for 9 hrs before current time
 //   5 : Average of eight 3 hr AP indicies from 12 to 33 hrs prior to current time
 //   6 : Average of eight 3 hr AP indicies from 36 to 57 hrs prior to current time
} estk_msiseINDEX; //индексы солнечной активности
typedef struct{INT iyd; DBL sec;} estk_msiseDATE;

typedef struct{
	DBL alt;    // высота в км
	DBL glat;   // геодезическая широта     [-90.,90]
	DBL glong;  // геодезическая долгота    [-180.,180.]
  DBL stl;    //local apparent solar time (hours), see note below
// Note:  Ut, Local Time, and Longitude are used independently in the model and are not of equal importance for every situation. For the most physically
// realistic calculation these three variables should be consistent (stl=sec/3600+glong/15).
}estk_msiseFLH;

typedef struct{
 DBL HE;   // HE NUMBER DENSITY(CM-3)
 DBL O;    // O NUMBER DENSITY(CM-3)
 DBL N2;   // N2 NUMBER DENSITY(CM-3)
 DBL O2;   // O2 NUMBER DENSITY(CM-3)
 DBL AR;   // AR NUMBER DENSITY(CM-3)
 DBL RHO;  // TOTAL MASS DENSITY(GM/CM3)
 DBL H;    // H NUMBER DENSITY(CM-3)
 DBL N;    // N NUMBER DENSITY(CM-3)
 DBL ANM;  // Anomalous oxygen NUMBER DENSITY(CM-3) только в модели MSISE-00, для MSISE-90 =0.
 DBL TINF; // EXOSPHERIC TEMPERATURE
 DBL TG;   // TEMPERATURE AT ALT
}estk_msiseATM;

typedef struct{estk_msise_PARMB ram; estk_msise_POLY  pol; estk_msise_GTS3C gts; estk_msise_MES mes; const estk_msise_TAB_MSISE *tab; }  estk_msise_PAR;
//-------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct{
 DBL   F10_7; // Индекс солнечной активности, равный плотности потока радиоизлучения Солнца на волне длиной 10.7 см, 10^-22Вт/(м^2Гц)
 DBL   F81;   // Средне-взвешенное за 81 сутки значение индекса F10_7 , 10^-22Вт/(м^2Гц)
 DBL   Kp;    // Квазилогарифмический, планетарный среднесуточный индекс геомагнитной активности
} estk_atm_SUNINDEX;
//-------------------------------------------------------------------------------------------------------------------------------------------------

typedef struct{
  DBL  time;  //полетное время в секундах
  DBL  R;     //компонента вектора ускорения, м/с
  DBL  N;     //компонента вектора ускорения, м/с
  DBL  B;     //компонента вектора ускорения, м/с
} estk_RNB_ACC;

typedef struct{
 estk_RNB_ACC *acc;
 INT dim;
 INT len;
 estkGregorianDate UTC; //Время начала маневра
 DBL M0;                //начальная масса кг
 DBL P;                 //тяга, н
 DBL q;                 //расход массы кг/c
 DBL Mt;                //оставшаяся масса кг
}estk_RNB_ACC_TABLE;

typedef struct{
  estk_RNB_ACC_TABLE  *rec;
  INT                 dim;    // Количество включений
  INT                 len;    // Память под rec
} estk_DU;                    // параметры работы ДУ;
//-------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct{
  DBL  mu;         // MU  тыс.км.^3/тыс.сек.^2
  DBL  R;          // Радиус планеты в тыс км
  INT  flag;       // Планета учитывается, если flag=estkOk
  DBL  r_grav;     //Область действия нецентральности поля, тыс. км
  DBL  r_atm;      //Область действия атмосферы, тыс. км
  DBL  x[6];       //Вектор положения и скорости планеты, тыс. км, тыс км/тыс сек
} estkPlanetParam;
//-------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct {
  INT               stateErr;    // код ошибки интегрирования
  INT               metod;       // Метод интегрирования: Рунге-Кутты 4 порядка или неявный метод Адамса enum {estkRUKU4,estkRK8C,estkSHAMPINE_GORDON};
  INT               mode;        // Кол-во параметров интегрирования 6 или 42
  DBL               sunwind;     // Коэфф. солнечного давл. в долях MU Солнца * MU_SUN
  INT               iau;         // Модель вращения Земли {iau2000a,iau2000b,iau1980}
  estkPlanetField   *grvEarth;   // Указатель на таблицу с коэффициентами гравитационной модели
  estkJPLDETable    *deJPL;      // Указатель на таблицу с ежегодником
  INT               gravDim;     // Порядок и степень гравитационной модели
  INT               gravmodel;   // {estkPZ90,estkPZ90_2,estkEGM96,estkEGM2008,estkGMT2,estkJGM1,estkJGM2,estkJGM3...}
  DBL               gammaEarth;  // -1.5*sqrt(5.)*nC20*MU*EARTHRADIUS*EARTHRADIUS тыс.км.^5/тыс.сек.^2
  DBL               emrat; 	     // Отношение масс Земля/Луна         ,берется из Ежегодника

  estkPlanetParam   planet_param[11];

  DBL               toGRH[9];    // Матрица перевода из J2000 в гринвич на момент начальных условий
  DBL               r;           // Расстояние до центрального тела, тыс. км.
  estkJulianDate    jdTAI0;      // Время начальных условий в шкале TAI для расчета возмущений планет
  estkGregorianDate UTC0;        // Время начальных условий в шкале UTC
  estkGregorianDate UTC;         // Текушее время интегрирования в шкале UTC
  INT               typeATM;     // тип атмосферы {estkATM1977,estkATM1981,estkATM1990,estkATM2001,estkATM2005,estkATM_MSISE1990,estkATM_MSISE2000};
  INT               typeDE;      // enum {estkMOONSUN,estkDE403,estkDE405,estkDE414,estkDE421 ...};
  DBL               balcoef;     // баллистический коэффициент м^3/с^2/кг
  estk_DU           *du;         // Указатель на параметры работы ДУ
  DBL               mass;        // масса кг (оставшаяся в ходе маневра)
  INT               (*Rightf)(VOI*,INT,DBL,DBL*,DBL*); //Указатель на функцию расчета правых частей
  INT               accPlanet;      // Учет воздействия планет
  INT               accSunpr;       // Учет воздействия давления сил солнечной радиации
  INT               accField;       // Учет нецентральности гавитационного поля Земли
  INT               accAtm;         // Учет атмосферы Земли
  INT               accTideMoon;     // Учет воздействия приливов и отливов Луны возможно жругих планет)
  INT               accTideSun;     // Учет воздействия приливов и отливов Солнца (возможно жругих планет)
  INT               yes_use_iau;    // если estkOk (по умолчанию), то в случае получения результата интегрирования в WGS-84, матрица вращения пересчитывается,
                                    // иначе, матрица протягивается от момента начальных условий
  INT               count_Rightf;   // Количество вызовоф функции правых частей
  DBL               sv[42];         // Искомые параметры интегрирования mode штук
  DBL               h;              // шаг интегрирования в тыс секунд
  DBL               t;              // Текущее время интегрирования [тыс. сек.]
  INT               variant;        // номер варианта для rk8c [0,1,2,3,4] и флаг для Shampine-Gordon
  INT               np;
  DBL               meps[42];       // массивы для работы методов интегрирования
  INT               flagFirstExec;  //Флаг вычисления первого прогноза, сделан для организации разгона
  DBL               m[42*6];        //Для RK8C нужно 42*6, а для Shampine-Gordon 42*1
  DBL               p0[42];
  DBL               p7[42];
  DBL               *p[6];
  DBL               prevt;          // предыдущее время на которое интегрировали

  DBL               phi[42][17],alpha[12],beta[12],v[12],w[12],psi[12],sig[13],g[13],hold,delsgn,x;  //переменные Shampine-Gordon
  DBL               eps0;                                                                            //переменные Shampine-Gordon Desired relative accuracy of the solution; updated
  DBL               abserr;                                                                          //переменные Shampine-Gordon Desired absolute accuracy of the solution; updated
  INT               k,kold,phase,state;
} estkIntegra;                //Основная структура инициализации прогноза

//                   cntr.prn  - 0 -- не печатать характ.
//                               1 -- включить печать
//                   cntr.b    - 0 -- режим отчески не включен
//                               1 -- отсечка по абсолютн. знач.
//                               2 -- отсечка по относит. знач.
//                   cntr.bord     -- значение для отсечки.
typedef struct{ INT prn; INT b; DBL bord;} estk_CNTR_INVSVDZ; // управляющая структура SVDZ разложения



typedef struct{
  INT         nobs;            // Номер ИПа
  INT         nrts;            // Номер РТС
  INT         narmy;           // Номер В/Ч
  INT         type;            // 0- КАММА-Н; 1- КАММА-A
  INT         quartz;
  INT         ant;             // Код антенны
  INT         liter;           // Литер КАМА-Н [0-8]
  DBL         x;               // Координата x станции, WGS-84, м
  DBL         y;               // Координата y станции, WGS-84, м
  DBL         z;               // Координата z станции, WGS-84, м
  CHR         name[64];        // Название станции
} estkKAMA_STATION;            // Параметры станции КАМА

typedef struct{
  INT         hvvp;            // h-ВВП
  INT         prd;             // Пр.Д
  INT         t_sec;           // времемя измерения от момента начала часа ВВП, сек
  INT         t_ms;            // времемя измерения от момента начала часа ВВП, мс
  INT         d;               // измеренное значение  дальности, м
  INT         gamma;           // измеренное значение  угла-места
  INT         az;              // измеренное значение  азимута
  DBL         T;               // Время ДМВ, сек внутри текущих суток
  DBL         R;               // Измерение дальности - нераскрытое
  DBL         AZ;              // Измерение азимута, рад
  DBL         GAMMA;           // Измерение угла места, рад
} estkKAMA_R_ANG;

typedef struct{
  INT           lenheader;        // Длина заголовка                  3 байта
  INT           typeinfo;         // Вид информации для ИТНП - 1      2 байта
  INT           typerts;          // Тип приемных средств             1 байт
  INT           nchan;            // Номер канала                     2 байта
  INT           nmas;             // Порядковый номер массива         3 байта
  INT           nmasp;            // Порядковый номер части массива   2 байта
  INT           typemsg;          // Тип посылки                      1 байт
  INT           closemas;         // Признак закрытия массива         1 байт
  INT           begdate;          // Дата начала приема               6 байт
  INT           begtm;            // Время начала приема              6 байт
  INT           enddate;          // Дата завершения приема           6 байт
  INT           endtm;            // Время завершения приема          6 байт
  INT           dimpack;          // Количество принятых посылок      3 байта
  INT           dimpackerr;       // Количество принятых посылок с ош.3 байта
  INT           dimpackkey;       // Количество ключевых посылок      3 байта
  INT           day;              // Дата проведения сеанса            6 байт       // для 60-битовой посылки это день в месяце
  INT           tm;               // Время сеанса                     4 байт
  INT           n;                // Номер сеанса                     5 байт
  INT           nobs;             // Номер объекта                    3 байта
  INT           army;             // Признак В/Ч                      1 байт
  INT           nip;              // Номер НИПа                       2 байта
  INT           firstrts;         // Первый признак РТС               1 байт        // для 60-битовой посылки это тип РТС
  INT           secondrts;        // Второй признак РТС               1 байт        // для 60-битовой посылки это номер РТС на пункте
  INT           nrts;             // Номер комплекта РТС              1 байт
  INT           typeobr;          // Вид обработки                    1 байт
  INT           typemeas;         // Тип измерения                    2 байта
  INT           typesto;          // Признак столетия                 2 байта
}estk_headerMCCKAMA;              // Заголовок файла ЦУП ЦНИИМАШ (77 байт)

typedef struct{
  estk_headerMCCKAMA header;          // Заголовок
  INT                station;         // Номер станции в массиве
  INT                nobs;            // номер ИПа
  INT                nrts;            // номер РТС
  INT                typerts;         // тип РТС
  INT                narmy;           // номер В/Ч
  INT                day;             // число месяца
  INT                timeOn;          // время включения ПОЗУ, ЦМР 5 мин
  INT                nob;             // номер объекта
  INT                orbit;           // номер витка
  INT                tprn;            // признак телесинхронизации
  estkKAMA_R_ANG     *m;              // дальномерные и угловые измерения
  INT                dim;             // Количество измерений
  DBL                zoneB;           // Большая зона, м
  DBL                zoneS;           // Малая зона, м
  INT                state;           // Код инициализации
                                      // ==0 ок
                                      // ==1 не смогли открыть файл файл
                                      // ==2 проблемы с выделением памяти
                                      // ==3 проблемы считывания из файла
                                      // ==4 не дальномерные измерения
                                      // ==5 После исклюбчения недальномерных измерений ничего не осталось
                                      // ==6 Нет информации по пункту КАМА
                                      // ==7 Станция без кода антенны
} estkKAMA;                           // Измерения РТС КАМА


typedef struct{
  estkGregorianDate UTC;         //Время привязки измерения
  INT               prd;         //Тип измерений, 1- дальномерное, 5 - угловые
  DBL               R;           //Дальность, м
  DBL               V;           //Скорость изменения дальности, м/с
  DBL               zoneB;       // Большая зона, м
  DBL               zoneS;       // Малая зона, м
  INT               iznB,iznS;   // Номера зон
  DBL               AZ;          // Азимут, рад
  DBL               GM;          // Угол места, рад
  INT               nob;         // номер объекта
  INT               orbit;       // номер витка
  estkSV            ip;          // координаты изм. пункта в WGS84
  estkSV            ipJ2000;     // координаты изм. пункта в J2000
  INT               health;      // годность измерения (estkOk,estkError)
  INT               healthV;     // годность скоростного измерения (estkOk,estkError)
  INT               n;           // Номер измерения
  INT               station;     // Номер станции в массиве
  DBL            nevR,nevV,nevAZ,nevGM;
} estkKAMAINTR_REC;

typedef struct{
  estkKAMAINTR_REC *rec;
  INT dim;
} estkKAMAINTR;

typedef struct{
  INT n;          //количество измерений
  DBL M;          //математическое ожидание
  DBL sgm;        //сигма измерений
  DBL A;
  DBL B;
  DBL lineSGM;
  DBL sgmA;
  DBL sgmB;
  estkGregorianDate begUTC;
  estkGregorianDate endUTC;
  estkGregorianDate meanUTC;
} estkKAMASTAT;

typedef struct{ INT vabs; DBL t; DBL vec[6];  }estkFORM_Rec;    //время vabs в тактах БЦВК, время внутри суток, с, вектор в м, м/c WGS-84
typedef struct{ estkFORM_Rec *rec; INT dim; INT len;}estkFORM;        //измерения АСН, согласно формуляру N 100

EXT estkTableTAIUTC iauTaiUtc;
EXT estkTableFINALS iauFinals;
EXT estkTableFINALS iauFinals2000A;
EXT estkPlanetField tabPZ90;
EXT estkPlanetField tabPZ90_2;
EXT estkPlanetField tabEGM96;
EXT estkPlanetField tabEGM2008;
EXT estkPlanetField tabGMT2;
EXT estkPlanetField tabJGM1;
EXT estkPlanetField tabJGM2;
EXT estkPlanetField tabJGM3;
EXT estkPlanetField tabMarsBALMINO;
EXT estkPlanetField tabMarsGMM2B;
EXT estkPlanetField tabMars2001K;
EXT estkPlanetField tabMars50C;
EXT estkPlanetField tabMars8;
EXT estkSOLARTable  solarDATA;
EXT estkJPLDETable  tabDeJPL403;
EXT estkJPLDETable  tabDeJPL405;
EXT estkJPLDETable  tabDeJPL414;
EXT estkJPLDETable  tabDeJPL421;
EXT estkJPLDETable  tabDeJPL422;
EXT estkJPLDETable  tabDeJPL423;

EXT estkKAMA_STATION estk_KamaInfo[];
EXT DBL           estk_KamaR0j[];

EXT INT estkYesUT1minusUTC;         // Учет поправки UT1-UTC
EXT INT estkYesPolus;               // Учет движения полюсов Земли xp yp
EXT INT estkYesTAIminusUTC;         // Учет добавления TAI-UTC

typedef INT  DLL_E DLL_estkInitTable       (CHR*);                       EXT DLL_estkInitTable       DLL_Z estkInitTable;       // Иницализация ВСЕХ таблиц
typedef CHR* DLL_E DLL_estkTestInitTable   (CHR*);                       EXT DLL_estkTestInitTable   DLL_Z estkTestInitTable;   // Иницализация ВСЕХ таблиц, возвращает причину сбоя, если он есть
typedef INT  DLL_E DLL_estkInitTableTaiUtc (FILE*,estkTableTAIUTC*);     EXT DLL_estkInitTableTaiUtc DLL_Z estkInitTableTaiUtc; // Инициализация таблицы http://maia.usno.navy.mil/ser7/tai-utc.dat
typedef INT  DLL_E DLL_estkInitTableFinals (FILE*,estkTableFINALS*);     EXT DLL_estkInitTableFinals DLL_Z estkInitTableFinals; // Инициализация таблицы http://maia.usno.navy.mil/ser7/finals2000A.data или finals.all
typedef INT  DLL_E DLL_estkInitGravField   (FILE*,estkPlanetField*,INT); EXT DLL_estkInitGravField   DLL_Z estkInitGravField;   // Инициализация коэффициентов разложения гравитационного поля
typedef INT  DLL_E DLL_estkInitJPLDE       (FILE*,estkJPLDETable*);      EXT DLL_estkInitJPLDE       DLL_Z estkInitJPLDE;       // Инициализация ежегодника JPL
typedef INT  DLL_E DLL_estkInitIPMDE       (char*,estkIPMDETable*);      EXT DLL_estkInitIPMDE       DLL_Z estkInitIPMDE;       // Инициализация ежегодника ИПМ
typedef INT  DLL_E DLL_estkInitSOLAR       (FILE*,estkSOLARTable*);      EXT DLL_estkInitSOLAR       DLL_Z estkInitSOLAR;       // Инициализация таблицы солнечной активности

typedef VOI  DLL_E DLL_estkClearTable           (VOI);              EXT DLL_estkClearTable           DLL_Z estkClearTable;           // Разрушает все таблицы
typedef VOI  DLL_E DLL_estkClearTaiUtc          (estkTableTAIUTC*); EXT DLL_estkClearTaiUtc          DLL_Z estkClearTaiUtc;          // Разрушает таблицу tai-utc.dat
typedef VOI  DLL_E DLL_estkClearFinals          (estkTableFINALS*); EXT DLL_estkClearFinals          DLL_Z estkClearFinals;          // Разрушает таблицу finals2000A.data или finals.all
typedef VOI  DLL_E DLL_estkClearGravField       (estkPlanetField*); EXT DLL_estkClearGravField       DLL_Z estkClearGravField;       // Деструктор таблицы коэффициентов разложения гравитационного поля
typedef INT  DLL_E DLL_estkFieldWriteForONBOARD (FILE*,INT,INT);    EXT DLL_estkFieldWriteForONBOARD DLL_Z estkFieldWriteForONBOARD; // Печать поля Земли
typedef VOI  DLL_E DLL_estkClearJPLDE           (estkJPLDETable*);  EXT DLL_estkClearJPLDE           DLL_Z estkClearJPLDE;           // Деструктор таблицы
typedef VOI  DLL_E DLL_estkClearSOLAR           (estkSOLARTable*);  EXT DLL_estkClearSOLAR           DLL_Z estkClearSOLAR;           // Деструктор таблицы
typedef VOI  DLL_E DLL_estkClearIPMDE           (estkIPMDETable*);  EXT DLL_estkClearIPMDE           DLL_Z estkClearIPMDE;           // Деструктор таблицы

typedef INT  DLL_E DLL_estk_ipmReadNU            (CHR*,estkGregorianDate*,estkSV*,INT*,INT*,DBL*,DBL*);      EXT DLL_estk_ipmReadNU            DLL_Z estk_ipmReadNU;           //Считывание НУ ко времени UTC
typedef INT  DLL_E DLL_estk_ipmWriteNU           (CHR*,estkGregorianDate*,estkSV*,INT,INT,DBL,DBL);          EXT DLL_estk_ipmWriteNU           DLL_Z estk_ipmWriteNU;          //Печать НУ  ко времени UTC
typedef INT  DLL_E DLL_estk_ipmReadNU_Universal  (FILE*,estkGregorianDate*,estkSV*,INT*,INT*,DBL*,DBL*,INT); EXT DLL_estk_ipmReadNU_Universal  DLL_Z estk_ipmReadNU_Universal; //Считывание НУ в J2000 ко времени UTC
typedef INT  DLL_E DLL_estk_ipmWriteNU_Universal (FILE*,estkGregorianDate*,estkSV*,INT,INT,DBL,DBL,INT);     EXT DLL_estk_ipmWriteNU_Universal DLL_Z estk_ipmWriteNU_Universal;//Печать НУ в J2000 ко времени UTC
typedef INT  DLL_E DLL_estk_NURead_Universal     (FILE*,estkNU*,INT yesOneString);                           EXT DLL_estk_NURead_Universal     DLL_Z estk_NURead_Universal;    //Считывание НУ
typedef INT  DLL_E DLL_estk_NUWrite_Universal    (FILE*,estkNU*,INT yesOneString);                           EXT DLL_estk_NUWrite_Universal    DLL_Z estk_NUWrite_Universal;   //Печать НУ
typedef INT  DLL_E DLL_estk_NURead               (CHR*,estkNU*);                                             EXT DLL_estk_NURead               DLL_Z estk_NURead;              //Считывание НУ
typedef INT  DLL_E DLL_estk_NUWrite              (CHR*,estkNU*);                                             EXT DLL_estk_NUWrite              DLL_Z estk_NUWrite;             //Печать НУ

typedef VOI  DLL_E DLL_estkTchebPosVel    (DBL,INT,DBL*,DBL*,DBL*);        EXT DLL_estkTchebPosVel    DLL_Z estkTchebPosVel;    // Расчет положения и скорости тела по полиному Чебышова
typedef INT  DLL_E DLL_estkJPLDE2IPMDE    (INT,estkIPMDETable*);           EXT DLL_estkJPLDE2IPMDE    DLL_Z estkJPLDE2IPMDE;    // Конвертер ежегодника JPL в ежегодник ИПМ

typedef INT  DLL_E DLL_estkIPMDEWrite     (FILE*,estkIPMDETable*);         EXT DLL_estkIPMDEWrite     DLL_Z estkIPMDEWrite;     // Бинарный файл ежегодника ИПМ

typedef INT  DLL_E DLL_estkPlanetGEO         (INT,DBL,DBL*,DBL*);                      EXT DLL_estkPlanetGEO         DLL_Z estkPlanetGEO;        //Вычисление планет в геоцентре
typedef INT  DLL_E DLL_estkAllPlanetGEO      (estkIntegra*,DBL);                       EXT DLL_estkAllPlanetGEO      DLL_Z estkAllPlanetGEO;     //Вычисление планет в геоцентре  в тыс.км и тыс. км/тыс сек в геоцентре
typedef INT  DLL_E DLL_estkExecPlanet        (estkGregorianDate*,INT,DBL*,INT);        EXT DLL_estkExecPlanet        DLL_Z estkExecPlanet;       //Солнце, Луна - гео, остальные в гелио, 6-мерн вект км и км/с
typedef INT  DLL_E DLL_estkExecPlanetSystem  (INT,estkGregorianDate*,INT,INT,estkSV*); EXT DLL_estkExecPlanetSystem  DLL_Z estkExecPlanetSystem; //Вычисление век. полож и скор пл. относительно другой в м и м/с
typedef INT  DLL_E DLL_estkAstroPlanetPosVel (DBL,INT,DBL*);                           EXT DLL_estkAstroPlanetPosVel DLL_Z estkAstroPlanetPosVel;//Расчет пол. и скор. Луны или Солнца в гео в J2000, [км], [км/c]
typedef INT  DLL_E DLL_estkJPLPlanetPosVel   (INT,DBL,INT,DBL*);                       EXT DLL_estkJPLPlanetPosVel   DLL_Z estkJPLPlanetPosVel;  //Выч. пл., бар. и Солнца в гео вектор[6] сост. пл. поJPL в [км] и [км/c]
typedef INT  DLL_E DLL_estkIPMPlanetPosVel   (estkIPMDETable*,DBL,INT,DBL*);           EXT DLL_estkIPMPlanetPosVel   DLL_Z estkIPMPlanetPosVel;  //Выч. пл., бар. и Солнца в гео вектор[6] сост. пл. поJPL в [км] и [км/c]

typedef VOI  DLL_E DLL_estkPlanetFieldAcc   (estkPlanetField*,DBL*,DBL*,INT); EXT DLL_estkPlanetFieldAcc   DLL_Z estkPlanetFieldAcc;   // расчет возмущающего ускорения в гринвиче [м/c^2] - входные данные в [м]
typedef VOI  DLL_E DLL_estkNorm2Unnorm      (estkPlanetField*);               EXT DLL_estkNorm2Unnorm      DLL_Z estkNorm2Unnorm;      // нормированные в ненормированные
typedef VOI  DLL_E DLL_estkUnnorm2Norm      (estkPlanetField*);               EXT DLL_estkUnnorm2Norm      DLL_Z estkUnnorm2Norm;      // ненормированные в нормированные
typedef DBL  DLL_E DLL_estkGravModel_R      (INT);                            EXT DLL_estkGravModel_R      DLL_Z estkGravModel_R;      // Радиус Земли
typedef DBL  DLL_E DLL_estkGravModel_MU     (INT);                            EXT DLL_estkGravModel_MU     DLL_Z estkGravModel_MU;     // MU Земли
typedef DBL  DLL_E DLL_estkGravModel_CR     (INT);                            EXT DLL_estkGravModel_CR     DLL_Z estkGravModel_CR;     // Коэффициент сжатия
typedef DBL  DLL_E DLL_estk_MU_DE           (INT,INT);                        EXT DLL_estk_MU_DE           DLL_Z estk_MU_DE;           // MU Планеты planet по ежегоднику type  тыс.км.^3/тыс.сек.^2
typedef DBL  DLL_E DLL_estk_R_DE            (INT,INT);                        EXT DLL_estk_R_DE            DLL_Z estk_R_DE;            // Радиус Планеты planet по ежегоднику type  тыс.км.
typedef DBL  DLL_E DLL_estk_EMRAT_DE        (INT);                            EXT DLL_estk_EMRAT_DE        DLL_Z estk_EMRAT_DE;        // Отношение Масс Земля/Луна по ежегоднику
typedef DBL  DLL_E DLL_estk_AU_DE           (INT);                            EXT DLL_estk_AU_DE           DLL_Z estk_AU_DE;           // астрономическая единица   по ежегоднику, км
typedef DBL  DLL_E DLL_estk_MU_DE_fromtable (estkJPLDETable*,INT);            EXT DLL_estk_MU_DE_fromtable DLL_Z estk_MU_DE_fromtable; // MU Планеты planet из указанной таблицы ежегодника в тыс.км.^3/тыс.сек.^2
typedef DBL  DLL_E DLL_estk_R_DE_fromtable  (estkJPLDETable*,INT);            EXT DLL_estk_R_DE_fromtable  DLL_Z estk_R_DE_fromtable;  // Радиус Планеты planet из указанной таблицы ежегодника в тыс.км.
typedef INT  DLL_E DLL_estk_GravDim         (INT);                            EXT DLL_estk_GravDim         DLL_Z estk_GravDim;         // размерность гравитационного поля

typedef DBL  DLL_E DLL_estk_Omega                  (INT);                                EXT DLL_estk_Omega                  DLL_Z estk_Omega;                 // Угл. скор. вращ. Земли (Марса) [рад/сек] в зависимости от типа iau
typedef INT  DLL_E DLL_estkGetMatrixJ2000ToGRH     (INT,estkGregorianDate*,DBL*);        EXT DLL_estkGetMatrixJ2000ToGRH     DLL_Z estkGetMatrixJ2000ToGRH;    // Матр. перевода из ИСК J2000 в Гринвич: iau; время UTC;
typedef INT  DLL_E DLL_estkGetMatrixGRHToJ2000     (INT,estkGregorianDate*,DBL*);        EXT DLL_estkGetMatrixGRHToJ2000     DLL_Z estkGetMatrixGRHToJ2000;    // Матр. перевода из ИСК Гринвич в J2000
typedef VOI  DLL_E DLL_estkExtendMatrixJ2000ToGRH  (INT,DBL*,DBL*);                      EXT DLL_estkExtendMatrixJ2000ToGRH  DLL_Z estkExtendMatrixJ2000ToGRH; // Делает из матр. [3x3] J2000->Гринвич матрицу [9x9]
typedef VOI  DLL_E DLL_estkExtendMatrixGRHToJ2000  (INT,DBL*,DBL*);                      EXT DLL_estkExtendMatrixGRHToJ2000  DLL_Z estkExtendMatrixGRHToJ2000; // Делает из матр. [3x3] Гринвич->J2000 матрицу [9x9]
typedef INT  DLL_E DLL_estkJ2000ToGRH              (INT,estkGregorianDate*,estkSV*);     EXT DLL_estkJ2000ToGRH              DLL_Z estkJ2000ToGRH;             // Перевод 9-мерн. вектора  из J2000 в Гринвич, первый пар - iau
typedef INT  DLL_E DLL_estkGRHToJ2000              (INT,estkGregorianDate*,estkSV*);     EXT DLL_estkGRHToJ2000              DLL_Z estkGRHToJ2000;             // Перевод 9-мерн. вектора  из Гринвич в J2000, первый пар - iau
typedef INT  DLL_E DLL_estkTEMEToJ2000             (INT,INT,estkGregorianDate*,estkSV*); EXT DLL_estkTEMEToJ2000             DLL_Z estkTEMEToJ2000;            // TEME-True Equator, Mean Equinox
typedef INT  DLL_E DLL_estkJ2000ToTEME             (INT,INT,estkGregorianDate*,estkSV*); EXT DLL_estkJ2000ToTEME             DLL_Z estkJ2000ToTEME;            // Перевод 9-мерного вектора состояния из J2000 в TEME
typedef INT  DLL_E DLL_estkFIXToJ2000              (INT,estkGregorianDate*,estkSV*);     EXT DLL_estkFIXToJ2000              DLL_Z estkFIXToJ2000;             // Перевод фикс гринвича на момент фиксации UTC в J2000
typedef INT  DLL_E DLL_estkJ2000ToFIX              (INT,estkGregorianDate*,estkSV*);     EXT DLL_estkJ2000ToFIX              DLL_Z estkJ2000ToFIX;             // Перевод J2000 в фикс гринвич на момент фиксации UTC
typedef VOI  DLL_E DLL_estkRotateJ2000ToGRH        (INT,DBL*,DBL*,DBL);                  EXT DLL_estkRotateJ2000ToGRH        DLL_Z estkRotateJ2000ToGRH;       // матр. [3x3] J2000->WGS84 за счет поворота Земли на зад. время
typedef VOI  DLL_E DLL_estkRotateGRHToJ2000        (INT,DBL*,DBL*,DBL);                  EXT DLL_estkRotateGRHToJ2000        DLL_Z estkRotateGRHToJ2000;       // матр. [3x3] WGS84->J2000 за счет поворота Земли на зад. время
typedef VOI  DLL_E DLL_estkGetMatrix_N_M           (INT,DBL,DBL*,DBL*,DBL*,DBL*,DBL*);   EXT DLL_estkGetMatrix_N_M           DLL_Z estkGetMatrix_N_M;          // Расчет матриц прецессии и нутации
typedef INT  DLL_E DLL_estkGetMatrixTEMEToJ2000    (INT,INT,estkGregorianDate*,DBL*);    EXT DLL_estkGetMatrixTEMEToJ2000    DLL_Z estkGetMatrixTEMEToJ2000;   // Матрица перевода из TEME в ИСК J2000  iau, тип ежегодника;
typedef INT  DLL_E DLL_estkGetMatrixJ2000ToTEME    (INT,INT,estkGregorianDate*,DBL*);    EXT DLL_estkGetMatrixJ2000ToTEME    DLL_Z estkGetMatrixJ2000ToTEME;   // Матрица перевода из ИСК J2000 в TEME  iau, тип ежегодника;
typedef VOI  DLL_E DLL_estkGetMatrXYZ2RNB          (DBL*,DBL*);                          EXT DLL_estkGetMatrXYZ2RNB          DLL_Z estkGetMatrXYZ2RNB;         // Матрица перевода из xyz в rnb x[3] результат: матрица 3x3
typedef VOI  DLL_E DLL_estk_iau_pmat76             (DBL, DBL*);                          EXT DLL_estk_iau_pmat76             DLL_Z estk_iau_pmat76;            // IAU 1976 матрица прецессии Земли
typedef DBL  DLL_E DLL_estk_iau_Ecliptic1980       (DBL);                                EXT DLL_estk_iau_Ecliptic1980       DLL_Z estk_iau_Ecliptic1980;      // IAU 1980 Средний наклон эклиптики к экватору Земли
typedef VOI  DLL_E DLL_estkExtendMatrixJ2000ToTEME (DBL*,DBL*);                          EXT DLL_estkExtendMatrixJ2000ToTEME DLL_Z estkExtendMatrixJ2000ToTEME;// Делает из матрицы [3x3] J2000->TEME или TEME->J2000 матрицу [9x9]
typedef VOI  DLL_E DLL_estkExtendMatrixTEMEToJ2000 (DBL*,DBL*);                          EXT DLL_estkExtendMatrixTEMEToJ2000 DLL_Z estkExtendMatrixTEMEToJ2000;// Делает из матрицы [3x3] J2000->TEME или TEME->J2000 матрицу [9x9]

typedef DBL     DLL_E DLL_estkModDiffSV      (estkSV*,estkSV*);                      EXT DLL_estkModDiffSV      DLL_Z estkModDiffSV;
typedef DBL     DLL_E DLL_estkScalSV         (estkSV*,estkSV*);                      EXT DLL_estkScalSV         DLL_Z estkScalSV;
typedef DBL     DLL_E DLL_estkModSV          (estkSV*);                              EXT DLL_estkModSV          DLL_Z estkModSV;
typedef VOI     DLL_E DLL_estkNegSV          (estkSV*,estkSV*);                      EXT DLL_estkNegSV          DLL_Z estkNegSV;         // par1=-par2;
typedef estkSV* DLL_E DLL_estkDiffSV         (estkSV*,estkSV*,estkSV*);              EXT DLL_estkDiffSV         DLL_Z estkDiffSV;        // par1=par2-par3
typedef estkSV* DLL_E DLL_estkAddSV          (estkSV*,estkSV*,estkSV*);              EXT DLL_estkAddSV          DLL_Z estkAddSV;         // par1=par2+par3
typedef VOI     DLL_E DLL_estkCoefMultSV     (estkSV*,estkSV*,DBL);                  EXT DLL_estkCoefMultSV     DLL_Z estkCoefMultSV;    // par1=par2*DBL
typedef DBL*    DLL_E DLL_estkVecMd          (DBL*,DBL,DBL*);                        EXT DLL_estkVecMd          DLL_Z estkVecMd;         // par3=par1*DBL
typedef DBL*    DLL_E DLL_estkVecAdd         (DBL*,DBL*,DBL*);                       EXT DLL_estkVecAdd         DLL_Z estkVecAdd;        // par3=par1+par2 сложение трехмерных векторов
typedef DBL*    DLL_E DLL_estkVecDif         (DBL*,DBL*,DBL*);                       EXT DLL_estkVecDif         DLL_Z estkVecDif;        // par3=par1-par2 вычитание трехмерных векторов
typedef DBL     DLL_E DLL_estkScal           (DBL*,DBL*);                            EXT DLL_estkScal           DLL_Z estkScal;
typedef DBL     DLL_E DLL_estkMod            (DBL*);                                 EXT DLL_estkMod            DLL_Z estkMod;
typedef VOI     DLL_E DLL_estkNorm           (DBL*);                                 EXT DLL_estkNorm           DLL_Z estkNorm;          // Нормирование трехмерного вектора
typedef VOI     DLL_E DLL_estkVecMul         (DBL*,DBL*,DBL*);                       EXT DLL_estkVecMul         DLL_Z estkVecMul;        // векторное произведение par3=par1*par2
typedef DBL     DLL_E DLL_estkCosa           (DBL*,DBL*);                            EXT DLL_estkCosa           DLL_Z estkCosa;
typedef DBL     DLL_E DLL_estkDmod           (DBL,DBL);                              EXT DLL_estkDmod           DLL_Z estkDmod;          // x mod y
typedef DBL     DLL_E DLL_estkAnp            (DBL);                                  EXT DLL_estkAnp            DLL_Z estkAnp;           // приводит радианы к [0,2pi]
typedef DBL     DLL_E DLL_estkAnpm           (DBL);                                  EXT DLL_estkAnpm           DLL_Z estkAnpm;          // приводит радианы к [-pi,+pi]
typedef DBL     DLL_E DLL_estkAcose          (DBL);                                  EXT DLL_estkAcose          DLL_Z estkAcose;
typedef VOI     DLL_E DLL_estkCross          (DBL*,DBL*,DBL*);                       EXT DLL_estkCross          DLL_Z estkCross;
typedef VOI     DLL_E DLL_estkUnitv          (DBL*,DBL*);                            EXT DLL_estkUnitv          DLL_Z estkUnitv;
typedef VOI     DLL_E DLL_estkMatrixMul      (DBL*,DBL*,DBL*,INT,INT,INT);           EXT DLL_estkMatrixMul      DLL_Z estkMatrixMul;      // Перемножение матриц A[n*m] и B[m*k]
typedef VOI     DLL_E DLL_estkTransp         (DBL*,INT);                             EXT DLL_estkTransp         DLL_Z estkTransp;         // Транспонирование матрицы
typedef VOI     DLL_E DLL_estkTranspAB       (DBL*,DBL*,INT,INT);                    EXT DLL_estkTranspAB       DLL_Z estkTranspAB;       // a[n,m]->b[m,n] a,b,n,m
typedef VOI     DLL_E DLL_estkGauss          (DBL*,DBL*,DBL*,INT);                   EXT DLL_estkGauss          DLL_Z estkGauss;          // Решение системы методом Гаусса
typedef INT     DLL_E DLL_estkInvMatrixGauss (DBL*,DBL*,INT);                        EXT DLL_estkInvMatrixGauss DLL_Z estkInvMatrixGauss; // Обращение матрицы методом Гаусса, мксимальный размер матрицы 8x8
typedef DBL     DLL_E DLL_estk_MHK_fi        (DBL*,INT);                             EXT DLL_estk_MHK_fi        DLL_Z estk_MHK_fi;
typedef INT     DLL_E DLL_estk_MHK           (INT,DBL*,DBL*,INT,INT,DBL*);           EXT DLL_estk_MHK           DLL_Z estk_MHK;
typedef INT     DLL_E DLL_estk_inv_mat_svdz  (DBL*,DBL*,INT,estk_CNTR_INVSVDZ*);     EXT DLL_estk_inv_mat_svdz  DLL_Z estk_inv_mat_svdz;  // Обращение матрицы с использованием SVD-разложения
typedef INT     DLL_E DLL_estk_pinv_mat_svdz (DBL*,DBL*,INT,INT,estk_CNTR_INVSVDZ*); EXT DLL_estk_pinv_mat_svdz DLL_Z estk_pinv_mat_svdz; // Построение псевдообратной матрицы с использованием сингулярного  разложения

typedef INT DLL_E DLL_estkYear                       (estkGregorianDate*);                                 EXT DLL_estkYear                       DLL_Z estkYear;
typedef INT DLL_E DLL_estkMonth                      (estkGregorianDate*);                                 EXT DLL_estkMonth                      DLL_Z estkMonth;
typedef INT DLL_E DLL_estkDay                        (estkGregorianDate*);                                 EXT DLL_estkDay                        DLL_Z estkDay;
typedef INT DLL_E DLL_estkHour                       (estkGregorianDate*);                                 EXT DLL_estkHour                       DLL_Z estkHour;
typedef INT DLL_E DLL_estkMin                        (estkGregorianDate*);                                 EXT DLL_estkMin                        DLL_Z estkMin;
typedef INT DLL_E DLL_estkSec                        (estkGregorianDate*);                                 EXT DLL_estkSec                        DLL_Z estkSec;
typedef DBL DLL_E DLL_estkDSec                       (estkGregorianDate*);                                 EXT DLL_estkDSec                       DLL_Z estkDSec;
typedef VOI DLL_E DLL_estkGregorianDateToJulianDate  (estkGregorianDate*,estkJulianDate*);                 EXT DLL_estkGregorianDateToJulianDate  DLL_Z estkGregorianDateToJulianDate;  // Григ. дата в юл. представ. MJD 
typedef VOI DLL_E DLL_estkJulianDateToGregorianDate  (estkJulianDate*,estkGregorianDate*);                 EXT DLL_estkJulianDateToGregorianDate  DLL_Z estkJulianDateToGregorianDate;  // Юлианское представление в григорианскую дату
typedef VOI DLL_E DLL_estkFullJulianDateToJulianDate (DBL,estkJulianDate*);                                EXT DLL_estkFullJulianDateToJulianDate DLL_Z estkFullJulianDateToJulianDate; // Полноценная юлианская дата в юлианскую дату
typedef DBL DLL_E DLL_estkFullJulianDate             (estkJulianDate*);                                    EXT DLL_estkFullJulianDate             DLL_Z estkFullJulianDate;             // Возвращает полноценную юлианскую дату
typedef DBL DLL_E DLL_estkE2000JulianDate            (estkJulianDate*);                                    EXT DLL_estkE2000JulianDate            DLL_Z estkE2000JulianDate;            // Возвращает юлианскую дату эпохи 2000 года
typedef DBL DLL_E DLL_estkE1950JulianDate            (estkJulianDate*);                                    EXT DLL_estkE1950JulianDate            DLL_Z estkE1950JulianDate;            // Возвращает юлианскую дату эпохи 1950 года
typedef DBL DLL_E DLL_estkMJDJulianDate              (estkJulianDate*);                                    EXT DLL_estkMJDJulianDate              DLL_Z estkMJDJulianDate;              // Возвращает юлианскую дату эпохи MJD
typedef DBL DLL_E DLL_estkTAIminusUTC                (estkGregorianDate*);                                 EXT DLL_estkTAIminusUTC                DLL_Z estkTAIminusUTC;                // DELTAT=TAI-UTC
typedef DBL DLL_E DLL_estkDeltaBetweenUTC            (estkGregorianDate*,estkGregorianDate*);              EXT DLL_estkDeltaBetweenUTC            DLL_Z estkDeltaBetweenUTC;            // dTAI=UTC2-UTC1
typedef VOI DLL_E DLL_estkUTCSU2UTC                  (estkGregorianDate*,estkGregorianDate*);              EXT DLL_estkUTCSU2UTC                  DLL_Z estkUTCSU2UTC;                  // Конвертирует UTC(SU) в UTC
typedef VOI DLL_E DLL_estkUTC2UTCSU                  (estkGregorianDate*,estkGregorianDate*);              EXT DLL_estkUTC2UTCSU                  DLL_Z estkUTC2UTCSU;                  // Конвертирует UTC в UTC(SU)
typedef VOI DLL_E DLL_estkAddTAISecToUTC             (estkGregorianDate*,DBL);                             EXT DLL_estkAddTAISecToUTC             DLL_Z estkAddTAISecToUTC;             // добавляет к UTC дате атомные секунды
typedef DBL DLL_E DLL_estkLeapGPS                    (estkGregorianDate*);                                 EXT DLL_estkLeapGPS                    DLL_Z estkLeapGPS;                    // Расчет Leap секунды GPS
typedef INT DLL_E DLL_estkDate2Jd                    (INT);                                                EXT DLL_estkDate2Jd                    DLL_Z estkDate2Jd;
typedef INT DLL_E DLL_estkJd2Date                    (INT);                                                EXT DLL_estkJd2Date                    DLL_Z estkJd2Date;
typedef INT DLL_E DLL_estkLastBigYear                (estkGregorianDate*);                                 EXT DLL_estkLastBigYear                DLL_Z estkLastBigYear;                // последний високосный год к дате
typedef INT DLL_E DLL_estkNA                         (estkGLNDate*);                                       EXT DLL_estkNA                         DLL_Z estkNA;                         // номер суток с последнего високосного года
typedef INT DLL_E DLL_estkN4                         (estkGLNDate*);                                       EXT DLL_estkN4                         DLL_Z estkN4;                         // номер четырехлетнего периода (==1 в 1996 году)
typedef INT DLL_E DLL_estkDayOfYear                  (estkGregorianDate*);                                 EXT DLL_estkDayOfYear                  DLL_Z estkDayOfYear;                  // номер суток в годе, начинается с 1
typedef DBL DLL_E DLL_estk_iau_gstime1980            (DBL);                                                EXT DLL_estk_iau_gstime1980            DLL_Z estk_iau_gstime1980;
typedef VOI DLL_E DLL_estkUTC2JulianDate             (estkGregorianDate*,estkJulianDate*);                 EXT DLL_estkUTC2JulianDate             DLL_Z estkUTC2JulianDate;             // перевод UTC в Юлианскую дату
typedef VOI DLL_E DLL_estk_iau_getNorthPole          (estkGregorianDate*,DBL*,DBL*,DBL*,INT);              EXT DLL_estk_iau_getNorthPole          DLL_Z estk_iau_getNorthPole;

//typedef DBL DLL_E DLL_estkDeltaBetweenGPS            (estkGPSDate*,estkGPSDate*);                          EXT DLL_estkDeltaBetweenGPS            DLL_Z estkDeltaBetweenGPS;            // d=GPS2-GPS1
//typedef VOI DLL_E DLL_estkAddTAISecToGPS             (estkGPSDate*,DBL);                                   EXT DLL_estkAddTAISecToGPS             DLL_Z estkAddTAISecToGPS;             // добавляет к GPS дате атомные секунды
typedef VOI DLL_E DLL_estkUTC2GPS                    (estkGregorianDate*,estkGPSDate*,estkGPSClock*);      EXT DLL_estkUTC2GPS                    DLL_Z estkUTC2GPS;                    // Перевод UTC даты в GPS дату
typedef VOI DLL_E DLL_estkGPS2UTC                    (estkGPSDate*,estkGregorianDate*,estkGPSClock*);      EXT DLL_estkGPS2UTC                    DLL_Z estkGPS2UTC;                    // Перевод GPS даты в UTC дату

typedef DBL DLL_E DLL_estkDeltaBetweenGLN            (estkGLNDate*,estkGLNDate*);                          EXT DLL_estkDeltaBetweenGLN            DLL_Z estkDeltaBetweenGLN;            // d=GLN2-GLN1
typedef VOI DLL_E DLL_estkAddTAISecToGLN             (estkGLNDate*,DBL);                                   EXT DLL_estkAddTAISecToGLN             DLL_Z estkAddTAISecToGLN;             // добавляет к GLN дате атомные секунды
typedef VOI DLL_E DLL_estkUTC2GLN                    (estkGregorianDate*,estkGLNDate*,estkGLNClock*);      EXT DLL_estkUTC2GLN                    DLL_Z estkUTC2GLN;                    // Перевод UTC даты в ГЛОНАСС дату
typedef VOI DLL_E DLL_estkGLN2UTC                    (estkGLNDate*,estkGregorianDate*,estkGLNClock*);      EXT DLL_estkGLN2UTC                    DLL_Z estkGLN2UTC;                    // Перевод ГЛОНАСС даты в UTC дату

typedef estkGregorianDate* DLL_E DLL_estkGPSZeroDate(VOI); EXT DLL_estkGPSZeroDate DLL_Z estkGPSZeroDate;  // UTC дата, соответствующая началу отсчета времени GPS
typedef estkGregorianDate* DLL_E DLL_estkGLNZeroDate(VOI); EXT DLL_estkGLNZeroDate DLL_Z estkGLNZeroDate;  // UTCSU дата, соответствующая началу отсчета времени ГЛОНАСС

typedef DBL DLL_E DLL_estk_atm_ro               (estkGregorianDate*,DBL*,estk_atm_SUNINDEX*,INT,INT);      EXT DLL_estk_atm_ro               DLL_Z estk_atm_ro;              // Расчет плотности атмосферы кг/м^3, вектор в км
typedef VOI DLL_E DLL_estk_SunNormVectorWGS84   (DBL,DBL*);                                                EXT DLL_estk_SunNormVectorWGS84   DLL_Z estk_SunNormVectorWGS84;  // Направление на Солнце во вр. Гринвиче  (ед. вектор)
typedef DBL DLL_E DLL_estk_atm_Get_F0_SunIndex  (DBL);                                                     EXT DLL_estk_atm_Get_F0_SunIndex  DLL_Z estk_atm_Get_F0_SunIndex; // Расчет среднесуточного индекса по средневзвешанному
typedef VOI DLL_E DLL_estk_atm_GetFixedSunIndex (estkGregorianDate*,estk_atm_SUNINDEX*);                   EXT DLL_estk_atm_GetFixedSunIndex DLL_Z estk_atm_GetFixedSunIndex;// Расчет всех 4 индексов по статическим коэффициентам
typedef INT DLL_E DLL_estk_atm_GetTableSunIndex (estkSOLARTable*,estkGregorianDate*,estk_atm_SUNINDEX*);   EXT DLL_estk_atm_GetTableSunIndex DLL_Z estk_atm_GetTableSunIndex;// Расчет всех 4 индексов по таблице
typedef INT DLL_E DLL_estk_atm_GetAcc           (estkSOLARTable*,estkGregorianDate*,estkSV*,DBL,INT,DBL*); EXT DLL_estk_atm_GetAcc           DLL_Z estk_atm_GetAcc;          // Расчет возмущающих ускорений м/c от солнечной радиации
typedef DBL DLL_E DLL_estk_roa1977              (DBL,DBL*,estk_atm_SUNINDEX*);                             EXT DLL_estk_roa1977              DLL_Z estk_roa1977;             // Плотностьатмосферы кг/м^3 ГОСТ 22721-77
typedef DBL DLL_E DLL_estk_roa1981              (INT,DBL*);                                                EXT DLL_estk_roa1981              DLL_Z estk_roa1981;             // Плотность атмосферы кг/м^3 ГОСТ 4401-81
typedef DBL DLL_E DLL_estk_roaMSISE             (estkGregorianDate*,DBL*,estk_atm_SUNINDEX*,INT);          EXT DLL_estk_roaMSISE             DLL_Z estk_roaMSISE;            // Плотность атмосферы кг/м^3 MSISE
typedef DBL DLL_E DLL_estk_roMars               (INT,DBL*);                                                EXT DLL_estk_roMars               DLL_Z estk_roMars;              // Плотность атмосферы Марса по зад. вект.

typedef INT DLL_E DLL_estk_msise_gtd (INT,estk_msise_PAR*,estk_msiseDATE*,estk_msiseFLH*,estk_msiseINDEX*,estk_msiseATM*); EXT DLL_estk_msise_gtd DLL_Z estk_msise_gtd;//MSISE атмосфера

typedef INT DLL_E DLL_estkInitForec(estkIntegra*,estkGregorianDate*,estkSV*,INT,INT,INT,DBL,INT,INT,INT,estk_DU*,INT,INT,DBL,DBL,INT(*Rightf)(VOI*,INT,DBL,DBL*,DBL*)); EXT DLL_estkInitForec DLL_Z estkInitForec;//Иниц. прогноза

typedef INT DLL_E DLL_estkExecForec                        (estkIntegra*,estkGregorianDate*,estkSV *sv,INT);              EXT DLL_estkExecForec                        DLL_Z estkExecForec;                       //Прогноз движения КА
typedef INT DLL_E DLL_estkPredictMatrix                    (estkIntegra*,DBL*,INT);                                       EXT DLL_estkPredictMatrix                    DLL_Z  estkPredictMatrix;                  //фунд. матр. решения dx/dx0 [м и м/c]
typedef INT DLL_E DLL_estkuplan                            (estkIntegra*,DBL*,DBL*);                                      EXT DLL_estkuplan                            DLL_Z estkuplan;
typedef VOI DLL_E DLL_estksunpr                            (estkIntegra*,DBL*,DBL,DBL*);                                  EXT DLL_estksunpr                            DLL_Z estksunpr;                           //солнечное давление
typedef VOI DLL_E DLL_estkTideMoonSun                      (estkIntegra*,DBL*,DBL*);                                      EXT DLL_estkTideMoonSun                      DLL_Z estkTideMoonSun;                     //Учет приливов от Луны и Солнца
typedef INT DLL_E DLL_estkView                             (estkSV*,estkSV*,DBL);                                         EXT DLL_estkView                             DLL_Z estkView;                            //проверяет видимость из sv1 точку sv2
typedef VOI DLL_E DLL_estkvargr                            (estkIntegra*,DBL*,DBL,DBL*);                                  EXT DLL_estkvargr                            DLL_Z estkvargr;
typedef VOI DLL_E DLL_estk_drvatm                          (estkIntegra*,estkGregorianDate*,DBL*,DBL*);                   EXT DLL_estk_drvatm                          DLL_Z estk_drvatm;                         //Расчет вариаций атмосферы
typedef VOI DLL_E DLL_estk_drvgrav                         (estkIntegra*,DBL*,DBL*);                                      EXT DLL_estk_drvgrav                         DLL_Z estk_drvgrav;                        //Расчет вариаций поля Земли
typedef VOI DLL_E DLL_estk_varsp                           (estkIntegra*,DBL*,DBL,DBL*);                                  EXT DLL_estk_varsp                           DLL_Z estk_varsp;                          //вариации солнечной активности
typedef VOI DLL_E DLL_estk_Get_AccDU                       (estkIntegra*,estkGregorianDate*,DBL*,DBL*);                   EXT DLL_estk_Get_AccDU                       DLL_Z estk_Get_AccDU;                      //x-вектор в тыс км accj ускорение
typedef VOI DLL_E DLL_estkPlanetON                         (estkIntegra*,INT);                                            EXT DLL_estkPlanetON                         DLL_Z estkPlanetON;                        //Включение планеты
typedef VOI DLL_E DLL_estkPlanetOFF                        (estkIntegra*,INT);                                            EXT DLL_estkPlanetOFF                        DLL_Z estkPlanetOFF;                       //Выключение планеты

typedef VOI DLL_E DLL_estk_UT1minusUTC_OFF (VOI); EXT DLL_estk_UT1minusUTC_OFF DLL_Z estk_UT1minusUTC_OFF;  // Учет поправки UT1-UTC
typedef VOI DLL_E DLL_estk_Polus_OFF       (VOI); EXT DLL_estk_Polus_OFF       DLL_Z estk_Polus_OFF;        // Учет движения полюсов Земли xp yp
typedef VOI DLL_E DLL_estk_TAIminusUTC_OFF (VOI); EXT DLL_estk_TAIminusUTC_OFF DLL_Z estk_TAIminusUTC_OFF;  // Учет добавления TAI-UTC
typedef VOI DLL_E DLL_estk_UT1minusUTC_ON  (VOI); EXT DLL_estk_UT1minusUTC_ON  DLL_Z estk_UT1minusUTC_ON;   // Учет поправки UT1-UTC
typedef VOI DLL_E DLL_estk_Polus_ON        (VOI); EXT DLL_estk_Polus_ON        DLL_Z estk_Polus_ON;         // Учет движения полюсов Земли xp yp
typedef VOI DLL_E DLL_estk_TAIminusUTC_ON  (VOI); EXT DLL_estk_TAIminusUTC_ON  DLL_Z estk_TAIminusUTC_ON;   // Учет добавления TAI-UTC

typedef INT DLL_E DLL_estk_SVToKepler                      (INT,estkKepler*,estkGregorianDate*,estkSV*);                  EXT DLL_estk_SVToKepler                      DLL_Z estk_SVToKepler;
typedef VOI DLL_E DLL_estk_SVFromKepler                    (INT,estkKepler*,estkGregorianDate*,estkSV*);                  EXT DLL_estk_SVFromKepler                    DLL_Z estk_SVFromKepler;
typedef VOI DLL_E DLL_estk_SVToKeplerUniversal             (estkKepler*,estkGregorianDate*,estkSV*,DBL,DBL);              EXT DLL_estk_SVToKeplerUniversal             DLL_Z estk_SVToKeplerUniversal;
typedef VOI DLL_E DLL_estk_SVFromKeplerUniversal           (estkKepler*,estkGregorianDate*,estkSV*,DBL);                  EXT DLL_estk_SVFromKeplerUniversal           DLL_Z estk_SVFromKeplerUniversal;
typedef VOI DLL_E DLL_estk_InitKepler                      (INT,estkKepler*,estkGregorianDate*,DBL,DBL,DBL,DBL,DBL);      EXT DLL_estk_InitKepler                      DLL_Z estk_InitKepler;                     //Иниц. кеплера на прох. перицентра
typedef VOI DLL_E DLL_estk_InitKeplerUniversal             (estkKepler*,estkGregorianDate*,DBL,DBL,DBL,DBL,DBL,DBL,DBL);  EXT DLL_estk_InitKeplerUniversal             DLL_Z estk_InitKeplerUniversal;            //Иниц. кеплера на прох. перицентра
typedef INT DLL_E DLL_estk_InitHyperbolaKeplerUniversalOut (estkKepler*,estkGregorianDate*,DBL,DBL,DBL*,INT,DBL,DBL);     EXT DLL_estk_InitHyperbolaKeplerUniversalOut DLL_Z estk_InitHyperbolaKeplerUniversalOut;//Иниц. отлетного гип. кеплера
typedef INT DLL_E DLL_estk_InitHyperbolaKeplerOut          (INT,estkKepler*,estkGregorianDate*,DBL,DBL,DBL*,INT);         EXT DLL_estk_InitHyperbolaKeplerOut          DLL_Z estk_InitHyperbolaKeplerOut;         //Иниц. отлетного гип. кеплера
typedef VOI DLL_E DLL_estk_InitHyperbolaKeplerUniversalIn  (estkKepler*,estkGregorianDate*,DBL,DBL,DBL,DBL,DBL*,DBL,DBL); EXT DLL_estk_InitHyperbolaKeplerUniversalIn  DLL_Z estk_InitHyperbolaKeplerUniversalIn; //Иниц. подлетного гип. кеплера
typedef VOI DLL_E DLL_estk_calc_dksi_eta_t                 (DBL,DBL,estkGregorianDate*,estkSV*,DBL*,DBL*,DBL*,DBL*,INT);  EXT DLL_estk_calc_dksi_eta_t                 DLL_Z estk_calc_dksi_eta_t;                //Картинная пл-ть

typedef DBL DLL_E DLL_estkLongitude (INT,estkSV*);                    EXT DLL_estkLongitude DLL_Z estkLongitude; // Долгота 0, 2pi
typedef DBL DLL_E DLL_estkLatitude  (INT,estkSV*);                    EXT DLL_estkLatitude  DLL_Z estkLatitude;  // Широта (-pi/2),(pi/2)
typedef DBL DLL_E DLL_estkHeight    (INT,estkSV*);                    EXT DLL_estkHeight    DLL_Z estkHeight;    // Высота [м]
typedef VOI DLL_E DLL_estkFLH2XYZ   (INT,DBL,DBL,DBL,DBL*,DBL*,DBL*); EXT DLL_estkFLH2XYZ   DLL_Z estkFLH2XYZ;   // Перевод широты (-pi/2,+pi/2) , долготы [0,2pi) и высоты (м) в x,y,z с учетом сжатия
typedef VOI DLL_E DLL_estkXYZ2FLH   (INT,DBL,DBL,DBL,DBL*,DBL*,DBL*); EXT DLL_estkXYZ2FLH   DLL_Z estkXYZ2FLH;   // Перевод x,y,z в широту (-pi/2,+pi/2) , долготу [0,2pi) и высоту (м) с учетом сжатия

typedef INT DLL_E DLL_estkRightf              (VOI*,INT,DBL,DBL*,DBL*);                EXT DLL_estkRightf              DLL_Z estkRightf;             // Правые части диф. уравнений движения КА
typedef INT DLL_E DLL_estkRk8c                (estkIntegra*,DBL,INT);                  EXT DLL_estkRk8c                DLL_Z estkRk8c;                // Интегрирование неявным методом Адамса
typedef INT DLL_E DLL_estkRuku4               (estkIntegra*,DBL);                      EXT DLL_estkRuku4               DLL_Z estkRuku4;               // Интегрирование методом Рунге-Кутты 4 порядка
typedef INT DLL_E DLL_estkRuku4step           (estkIntegra*,DBL);                      EXT DLL_estkRuku4step           DLL_Z estkRuku4step;           // Подпрограмма интегрирования методом Рунге-Кутты 4 порядка на один шаг
typedef INT DLL_E DLL_estkShampineGordon      (estkIntegra*,DBL);                      EXT DLL_estkShampineGordon      DLL_Z estkShampineGordon;      // Инт. Shampine, Gordon
typedef INT DLL_E DLL_estkShampineGordonStep  (estkIntegra*,DBL*,INT*);                EXT DLL_estkShampineGordonStep  DLL_Z estkShampineGordonStep;  // Инт. Shampine, Gordon на один шаг
typedef VOI DLL_E DLL_estkShampineGordonIntrp (estkIntegra*,DBL,DBL*);                 EXT DLL_estkShampineGordonIntrp DLL_Z estkShampineGordonIntrp; // Инте. методом  Shampine, Gordon: интерполяция
typedef DBL DLL_E DLL_estkDop853_InitStep     (estkIntegra*,DBL*,DBL*,DBL*,DBL*,DBL*); EXT DLL_estkDop853_InitStep     DLL_Z estkDop853_InitStep;     // Начальная инициализация шага интегрирования (Дорманд-Принц 8-порядок)
typedef INT DLL_E DLL_estkDop853              (estkIntegra*,DBL t);                    EXT DLL_estkDop853              DLL_Z estkDop853;              // Дорманд-Принц 8-порядок, разновидность методов Рунге-Кутта 8 порядка

typedef INT DLL_E DLL_estkIPMDEWriteForONBOARD (FILE*,INT,estkGregorianDate*,estkGregorianDate*,INT); EXT DLL_estkIPMDEWriteForONBOARD DLL_Z  estkIPMDEWriteForONBOARD;  //формирование ежегодника для enum {estkPC,estkTMS320C33,estkTMS320C6727}

typedef INT DLL_E DLL_estk_glnReadAlmanacFromFile (FILE*,estkGLNAlmanac*,INT);                              EXT DLL_estk_glnReadAlmanacFromFile DLL_Z estk_glnReadAlmanacFromFile; // Чтение алм. из файла
typedef VOI DLL_E DLL_estk_glnWriteAlmanacToFile  (FILE*,estkGLNAlmanac*,INT);                              EXT DLL_estk_glnWriteAlmanacToFile  DLL_Z estk_glnWriteAlmanacToFile;  // Запись алм. в файл
typedef INT DLL_E DLL_estk_glnInitAlmanacFromFile (CHR*,estkGLNAlmanac*,INT);                               EXT DLL_estk_glnInitAlmanacFromFile DLL_Z estk_glnInitAlmanacFromFile; // Иниц. алм. из файла
typedef INT DLL_E DLL_estk_glnOutAlmanacToFile    (CHR*,estkGLNAlmanac*,INT);                               EXT DLL_estk_glnOutAlmanacToFile    DLL_Z estk_glnOutAlmanacToFile;    // Печать всего алм. в файл
typedef INT DLL_E DLL_estk_glnSVFromAlmanac       (estkGLNAlmanac*,estkGLNDate*,estkSV*,DBL*);              EXT DLL_estk_glnSVFromAlmanac       DLL_Z estk_glnSVFromAlmanac;       // Вектор состояния КА GPS
typedef VOI DLL_E DLL_estk_gln2UniversalAlmanac   (estkGLNAlmanac*,estkUniversalAlmanac*);                  EXT DLL_estk_gln2UniversalAlmanac   DLL_Z estk_gln2UniversalAlmanac;   // Конвертация алм. в унив алм
typedef VOI DLL_E DLL_estk_glnSVFromEphemeris     (estkGLNEphemeris*,DBL*,estkGLNDate*,estkSV*);            EXT DLL_estk_glnSVFromEphemeris     DLL_Z estk_glnSVFromEphemeris;     // Вектор состояния КА ГЛОНАСС
typedef VOI DLL_E DLL_estkGLNrightf               (estkGLNEphemeris*,DBL*,DBL*);                            EXT DLL_estkGLNrightf               DLL_Z estkGLNrightf;               // Правые части, согласно ИКД
typedef VOI DLL_E DLL_estk_glnCreateAlmanacFromSV (estkGLNAlmanac*,estkGregorianDate*,estkSV*,INT,INT);     EXT DLL_estk_glnCreateAlmanacFromSV DLL_Z estk_glnCreateAlmanacFromSV; // Созд. алм. по вектору состояния
typedef VOI DLL_E DLL_estk_UniversalAlmanac2gln   (estkUniversalAlmanac*,estkGLNAlmanac*);                  EXT DLL_estk_UniversalAlmanac2gln   DLL_Z estk_UniversalAlmanac2gln;   // Конв. унив. алм.
typedef VOI DLL_E DLL_estk_glnRoundingAlmanac     (estkGLNAlmanac*);                                        EXT DLL_estk_glnRoundingAlmanac     DLL_Z estk_glnRoundingAlmanac;     // Округление данных
typedef VOI DLL_E DLL_estk_glnRoundingEphemeris   (estkGLNEphemeris*);                                      EXT DLL_estk_glnRoundingEphemeris   DLL_Z estk_glnRoundingEphemeris;   // Округление данных
typedef VOI DLL_E DLL_estk_glnRoundingClock       (estkGLNClock*);                                          EXT DLL_estk_glnRoundingClock       DLL_Z estk_glnRoundingClock;       // Округление данных
typedef INT DLL_E DLL_estk_glnCreateAlmanac       (estkGLNAlmanac*,estkGLNDate*,INT,INT);                   EXT DLL_estk_glnCreateAlmanac       DLL_Z estk_glnCreateAlmanac;       // Формирование алм.
typedef VOI DLL_E DLL_estk_glnInitAlmanac         (estkGLNAlmanac*,estkGLNDate*);                           EXT DLL_estk_glnInitAlmanac         DLL_Z estk_glnInitAlmanac;         // Иниц. алм. всей группировки
typedef VOI DLL_E DLL_estk_Almanac_gln2gps        (estkGLNAlmanac*,estkGPSAlmanac*);                        EXT DLL_estk_Almanac_gln2gps        DLL_Z estk_Almanac_gln2gps;        // ГЛОНАСС->GPS
typedef VOI DLL_E DLL_estk_Almanac_gps2gln        (estkGPSAlmanac*,estkGLNAlmanac*);                        EXT DLL_estk_Almanac_gps2gln        DLL_Z estk_Almanac_gps2gln;        //  GPS->ГЛОНАСС
typedef VOI DLL_E DLL_estk_glnAddPeriodToAlmanac  (estkGLNAlmanac*,INT);                                    EXT DLL_estk_glnAddPeriodToAlmanac  DLL_Z estk_glnAddPeriodToAlmanac;  // Доб. к алм. целого кол-ва периодов
typedef VOI DLL_E DLL_estk_glnEpochAlmanac        (estkGLNAlmanac*,estkGLNDate*);                           EXT DLL_estk_glnEpochAlmanac        DLL_Z estk_glnEpochAlmanac;
typedef VOI DLL_E DLL_estk_glnGetEphemerisEpoch   (estkGLNDate*,estkGLNDate*);                              EXT DLL_estk_glnGetEphemerisEpoch   DLL_Z estk_glnGetEphemerisEpoch;   // Время UTC эпохи

typedef INT DLL_E DLL_estk_gpsReadAlmanacFromFile (FILE*,estkGPSAlmanac*,INT);                              EXT DLL_estk_gpsReadAlmanacFromFile DLL_Z estk_gpsReadAlmanacFromFile; // Чтение альманака НКА GPS из файла разных форматов
typedef VOI DLL_E DLL_estk_gpsWriteAlmanacToFile  (FILE*,estkGPSAlmanac*,INT);                              EXT DLL_estk_gpsWriteAlmanacToFile  DLL_Z estk_gpsWriteAlmanacToFile;  // Запись альманака НКА GPS в файл разных форматов
typedef INT DLL_E DLL_estk_gpsInitAlmanacFromFile (CHR*,estkGPSAlmanac*,INT);                               EXT DLL_estk_gpsInitAlmanacFromFile DLL_Z estk_gpsInitAlmanacFromFile; // Инициализация альманахов всех НКА GPS из файла
typedef INT DLL_E DLL_estk_gpsOutAlmanacToFile    (CHR*,estkGPSAlmanac*,INT);                               EXT DLL_estk_gpsOutAlmanacToFile    DLL_Z estk_gpsOutAlmanacToFile;    // Печать всего альманаха в файл
typedef INT DLL_E DLL_estk_gpsSVFromAlmanac       (estkGPSAlmanac*,estkGPSDate*,estkSV*,DBL*);              EXT DLL_estk_gpsSVFromAlmanac       DLL_Z estk_gpsSVFromAlmanac;       // Вектор состояния КА GPS и матрица производных, время в UTC
typedef VOI DLL_E DLL_estk_gps2UniversalAlmanac   (estkGPSAlmanac*,estkUniversalAlmanac*);                  EXT DLL_estk_gps2UniversalAlmanac   DLL_Z estk_gps2UniversalAlmanac;   // Конвертация альманаха GPS в универсальный альманах
typedef VOI DLL_E DLL_estk_gpsSVFromEphemeris     (estkGPSEphemeris*,DBL*,estkGPSDate*,estkSV*,DBL*);       EXT DLL_estk_gpsSVFromEphemeris     DLL_Z estk_gpsSVFromEphemeris;     // Вектор состояния КА ГЛОНАСС и матрица производных, время в UTC
typedef VOI DLL_E DLL_estk_gpsAlmanacToa          (estkGPSDate*,INT*,DBL*);                                 EXT DLL_estk_gpsAlmanacToa          DLL_Z estk_gpsAlmanacToa;          // Возвращает ближайшее Toa алм. отн. входного времени GPS
typedef VOI DLL_E DLL_estk_gpsCreateAlmanacFromSV (estkGPSAlmanac*,estkGregorianDate*,estkSV*,INT);         EXT DLL_estk_gpsCreateAlmanacFromSV DLL_Z estk_gpsCreateAlmanacFromSV; // Создание альманаха GPS по вектору состояния
typedef VOI DLL_E DLL_estk_UniversalAlmanac2gps   (estkUniversalAlmanac*,estkGPSAlmanac*);                  EXT DLL_estk_UniversalAlmanac2gps   DLL_Z estk_UniversalAlmanac2gps;   // Конвертация универсального альманаха в альманах GPS
typedef VOI DLL_E DLL_estk_gpsRoundingAlmanac     (estkGPSAlmanac*);                                        EXT DLL_estk_gpsRoundingAlmanac     DLL_Z estk_gpsRoundingAlmanac;     // Округление данных альманаха GPS
typedef VOI DLL_E DLL_estk_gpsRoundingEphemeris   (estkGPSEphemeris*);                                      EXT DLL_estk_gpsRoundingEphemeris   DLL_Z estk_gpsRoundingEphemeris;   // Округление данных ефемерид GPS
typedef VOI DLL_E DLL_estk_gpsRoundingClock       (estkGPSClock*);                                          EXT DLL_estk_gpsRoundingClock       DLL_Z estk_gpsRoundingClock;       // Округление данных о времени
typedef INT DLL_E DLL_estk_gpsCreateAlmanac       (estkGPSAlmanac*,estkGPSDate*,INT);                       EXT DLL_estk_gpsCreateAlmanac       DLL_Z estk_gpsCreateAlmanac;       // Формирования альманаха НКА
typedef VOI DLL_E DLL_estk_gpsInitAlmanac         (estkGPSAlmanac*,estkGPSDate*);                           EXT DLL_estk_gpsInitAlmanac         DLL_Z estk_gpsInitAlmanac;         // Инициализация альманахов всей группировки
typedef VOI DLL_E DLL_estk_gpsEpochAlmanac        (estkGPSAlmanac*,estkGPSDate*);                           EXT DLL_estk_gpsEpochAlmanac        DLL_Z estk_gpsEpochAlmanac;
typedef VOI DLL_E DLL_estk_gpsGetEphemerisEpoch   (estkGPSDate*,estkGPSDate*);                              EXT DLL_estk_gpsGetEphemerisEpoch   DLL_Z estk_gpsGetEphemerisEpoch;

typedef INT DLL_E DLL_estk_glnInitUniversalAlmanacFromFile (CHR*,estkUniversalAlmanac*,INT); EXT DLL_estk_glnInitUniversalAlmanacFromFile DLL_Z estk_glnInitUniversalAlmanacFromFile;// Инициализация универсальных альманахов
typedef INT DLL_E DLL_estk_gpsInitUniversalAlmanacFromFile (CHR*,estkUniversalAlmanac*,INT); EXT DLL_estk_gpsInitUniversalAlmanacFromFile DLL_Z estk_gpsInitUniversalAlmanacFromFile;// Инициализация универсальных альманахов

typedef INT DLL_E DLL_estk_GLN_ImproveAlmanac (estkGLNAlmanac*,estkIntegra*,estkGLNDate*,estkGLNClock*,INT,INT,DBL,DBL*,DBL*,INT*); EXT DLL_estk_GLN_ImproveAlmanac DLL_Z estk_GLN_ImproveAlmanac; // Уточнение альманаха ГЛОНАСС
typedef INT DLL_E DLL_estk_GPS_ImproveAlmanac (estkGPSAlmanac*,estkIntegra*,estkGPSDate*,estkGPSClock*,INT,DBL,DBL,DBL*,DBL*,INT*); EXT DLL_estk_GPS_ImproveAlmanac DLL_Z estk_GPS_ImproveAlmanac; // Уточнение альманаха GPS

typedef INT DLL_E DLL_estk_glnImproveEphemeris (estkGLNEphemeris*,estkIntegra*,estkGLNDate*,estkGLNClock*,INT,INT,DBL,DBL,DBL*,DBL*);      EXT DLL_estk_glnImproveEphemeris DLL_Z estk_glnImproveEphemeris;
typedef INT DLL_E DLL_estk_gpsImproveEphemeris (estkGPSEphemeris*,estkIntegra*,estkGPSDate*,estkGPSClock*,INT,DBL,DBL,DBL,DBL,DBL*,DBL*,INT*); EXT DLL_estk_gpsImproveEphemeris DLL_Z estk_gpsImproveEphemeris;

typedef INT DLL_E DLL_estk_SVFromUniversalAlmanac      (estkUniversalAlmanac*,estkGregorianDate*,estkSV*);                        EXT DLL_estk_SVFromUniversalAlmanac      DLL_Z estk_SVFromUniversalAlmanac;     //Вектор состояния
typedef VOI DLL_E DLL_estkCreateUniversalAlmanacFromSV (estkUniversalAlmanac*,estkGregorianDate*,estkSV*,INT,INT);                EXT DLL_estkCreateUniversalAlmanacFromSV DLL_Z estkCreateUniversalAlmanacFromSV;//Созд. унив. алм.

typedef VOI DLL_E DLL_estkGLNClock2CompactGLNClock (estkGLNClock*,estkGLNCompactClock*); EXT DLL_estkGLNClock2CompactGLNClock DLL_Z estkGLNClock2CompactGLNClock;
typedef VOI DLL_E DLL_estkGPSClock2CompactGPSClock (estkGPSClock*,estkGPSCompactClock*); EXT DLL_estkGPSClock2CompactGPSClock DLL_Z estkGPSClock2CompactGPSClock;
typedef VOI DLL_E DLL_estkGPSION2CompactGPSION     (estkGPSION*,estkCompactGPSION*);     EXT DLL_estkGPSION2CompactGPSION     DLL_Z estkGPSION2CompactGPSION;

typedef VOI DLL_E DLL_estkUTC2Quarter         (estkGregorianDate*,estkGregorianDate*); EXT DLL_estkUTC2Quarter          DLL_Z estkUTC2Quarter;          // Выдает начало квартала для текущего времени
typedef VOI DLL_E DLL_estk_glnB1B2KP          (estkGregorianDate*,INT,DBL*,DBL*,INT*); EXT DLL_estk_glnB1B2KP           DLL_Z estk_glnB1B2KP;           // Расчет параметров B1,B2,KP на день - дату МДВ эпохи альманаха
typedef VOI DLL_E DLL_estkNextLeapGPS         (estkGPSDate*,INT*,INT*,INT*);           EXT DLL_estkNextLeapGPS          DLL_Z estkNextLeapGPS;          // Расчет параметров будущего значения Leap
typedef INT DLL_E DLL_estkSetTAISecToQuarter  (estkGregorianDate*,INT);                EXT DLL_estkSetTAISecToQuarter   DLL_Z estkSetTAISecToQuarter;   // добавуление коррекции +-1 или 0 в начал следующего квартала относительно UTC в таблицу TAIUTC
typedef VOI DLL_E DLL_estkLastDate_TableTaiUtc(estkGregorianDate*);                    EXT DLL_estkLastDate_TableTaiUtc DLL_Z estkLastDate_TableTaiUtc; // Возвращает дату последней коррекции секунды из таблицы iauTaiUTC

typedef INT  DLL_E DLL_estk_rnx_read_obs            (FILE*,estk_rnx_obs*);                        EXT DLL_estk_rnx_read_obs            DLL_Z estk_rnx_read_obs;           // RINEX чтение файла измерений
typedef INT  DLL_E DLL_estk_rnx_read_head_obs       (FILE*,estk_rnx_obs*);                        EXT DLL_estk_rnx_read_head_obs       DLL_Z estk_rnx_read_head_obs;      // RINEX чтение заголовка файла измерений
typedef INT  DLL_E DLL_estk_rnx_write_obs           (FILE*,estk_rnx_obs*);                        EXT DLL_estk_rnx_write_obs           DLL_Z estk_rnx_write_obs;          // RINEX запись файла измерений
typedef INT  DLL_E DLL_estk_rnx_write_head_obs      (FILE*,estk_rnx_obs*);                        EXT DLL_estk_rnx_write_head_obs      DLL_Z estk_rnx_write_head_obs;     // RINEX запись заголовка файла измерений
typedef INT  DLL_E DLL_estk_rnx_write_meas          (FILE*,estk_rnx_obs*,estk_rnx_Meas*);         EXT DLL_estk_rnx_write_meas          DLL_Z estk_rnx_write_meas;         // RINEX запись измерения
typedef INT  DLL_E DLL_estk_rnx_read_meas           (FILE*,estk_rnx_obs*,estk_rnx_Meas*);         EXT DLL_estk_rnx_read_meas           DLL_Z estk_rnx_read_meas;          // RINEX чтение измерения
typedef INT  DLL_E DLL_estk_rnx_read_gln            (FILE*,estk_rnx_gln*);                        EXT DLL_estk_rnx_read_gln            DLL_Z estk_rnx_read_gln;           // RINEX чтение файла эфемерид ГЛОНАСС
typedef INT  DLL_E DLL_estk_rnx_read_head_gln       (FILE*,estk_rnx_gln*);                        EXT DLL_estk_rnx_read_head_gln       DLL_Z estk_rnx_read_head_gln;
typedef INT  DLL_E DLL_estk_rnx_write_gln           (FILE*,estk_rnx_gln*);                        EXT DLL_estk_rnx_write_gln           DLL_Z estk_rnx_write_gln;          // RINEX запись файла эфемерид ГЛОНАСС
typedef INT  DLL_E DLL_estk_rnx_write_head_gln      (FILE*,estk_rnx_gln*);                        EXT DLL_estk_rnx_write_head_gln      DLL_Z estk_rnx_write_head_gln;     // RINEX запись заголовка файла эфемерид ГЛОНАСС
typedef INT  DLL_E DLL_estk_rnx_write_Ephemeris_gln (FILE*,estk_rnx_EphemerisGLN*);               EXT DLL_estk_rnx_write_Ephemeris_gln DLL_Z estk_rnx_write_Ephemeris_gln;// RINEX запись эфемериды ГЛОНАСС
typedef INT  DLL_E DLL_estk_rnx_read_gps            (FILE*,estk_rnx_gps*);                        EXT DLL_estk_rnx_read_gps            DLL_Z estk_rnx_read_gps;           // RINEX чтение файла эфемерид GPS
typedef INT  DLL_E DLL_estk_rnx_read_head_gps       (FILE*,estk_rnx_gps*);                        EXT DLL_estk_rnx_read_head_gps       DLL_Z estk_rnx_read_head_gps;
typedef INT  DLL_E DLL_estk_rnx_write_gps           (FILE*,estk_rnx_gps*);                        EXT DLL_estk_rnx_write_gps           DLL_Z estk_rnx_write_gps;          // RINEX запись файла эфемерид GPS
typedef INT  DLL_E DLL_estk_rnx_write_head_gps      (FILE*,estk_rnx_gps*);                        EXT DLL_estk_rnx_write_head_gps      DLL_Z estk_rnx_write_head_gps;     // RINEX запись заголовка файла эфемерид GPS
typedef INT  DLL_E DLL_estk_rnx_write_Ephemeris_gps (FILE*,estk_rnx_EphemerisGPS*);               EXT DLL_estk_rnx_write_Ephemeris_gps DLL_Z estk_rnx_write_Ephemeris_gps;// RINEX запись эфемериды GPS
typedef VOI  DLL_E DLL_estk_rnx_destroy_gps         (estk_rnx_gps *);                             EXT DLL_estk_rnx_destroy_gps         DLL_Z estk_rnx_destroy_gps;        // Разрушение объекта
typedef VOI  DLL_E DLL_estk_rnx_destroy_gln         (estk_rnx_gln *);                             EXT DLL_estk_rnx_destroy_gln         DLL_Z estk_rnx_destroy_gln;        // Разрушение объекта
typedef VOI  DLL_E DLL_estk_rnx_destroy_obs         (estk_rnx_obs *);                             EXT DLL_estk_rnx_destroy_obs         DLL_Z estk_rnx_destroy_obs;        // Разрушение объекта
typedef CHR* DLL_E DLL_estk_rnxtoFORTRANFormat      (DBL,INT);                                    EXT DLL_estk_rnxtoFORTRANFormat      DLL_Z estk_rnxtoFORTRANFormat;

typedef INT DLL_E DLL_estk_tle_Read           (FILE*,estkTLE*);                                            EXT DLL_estk_tle_Read           DLL_Z estk_tle_Read;          // Чтение TLE из файла
typedef INT DLL_E DLL_estk_tle_Write          (FILE*,estkTLE*);                                            EXT DLL_estk_tle_Write          DLL_Z estk_tle_Write;         // Печать двустрочных элементов
typedef INT DLL_E DLL_estk_tle_ExecSGP4_TEME  (estkTLE*,estkGregorianDate*,DBL*);                          EXT DLL_estk_tle_ExecSGP4_TEME  DLL_Z estk_tle_ExecSGP4_TEME; // Расчет вектора TEME  (6 компонент) из TLE (м и м/с)
typedef INT DLL_E DLL_estk_tle_ExecSGP4_J2000 (estkTLE*,estkGregorianDate*,DBL*,INT);                      EXT DLL_estk_tle_ExecSGP4_J2000 DLL_Z estk_tle_ExecSGP4_J2000;// Расчет вектора J2000 (6 компонент) из TLE (м и м/с)
typedef INT DLL_E DLL_estk_tle_ExecSGP4_SV    (estkTLE*,estkGregorianDate*,estkSV*,INT,INT);               EXT DLL_estk_tle_ExecSGP4_SV    DLL_Z estk_tle_ExecSGP4_SV;   // Расчет вектора (9 компонент) из TLE (м и м/с)
typedef INT DLL_E DLL_estk_tle_CreateFromSV   (estkTLE*,estkGregorianDate*,estkSV*,CHR*,INT,INT,CHR*,INT); EXT DLL_estk_tle_CreateFromSV   DLL_Z estk_tle_CreateFromSV;  // Создает TLE по вектору в J2000

typedef INT DLL_E DLL_estkDbl2Int0 (DBL);          EXT DLL_estkDbl2Int0 DLL_Z estkDbl2Int0;
typedef VOI DLL_E DLL_estkWarning  (CHR *warning); EXT DLL_estkWarning  DLL_Z estkWarning;                             // Глобальная ошибка

typedef CHR* DLL_E DLL_estkDPrint       (estkGregorianDate*);                       EXT DLL_estkDPrint       DLL_Z estkDPrint;      // Распечатка даты
typedef CHR* DLL_E DLL_estkDAYPrint     (estkGregorianDate*);                       EXT DLL_estkDAYPrint     DLL_Z estkDAYPrint;    // Распечатка дня
typedef CHR* DLL_E DLL_estkTIMEPrint    (DBL);                                      EXT DLL_estkTIMEPrint    DLL_Z estkTIMEPrint;   // Распечатка времени
typedef CHR* DLL_E DLL_estkAnglePrint   (DBL);                                      EXT DLL_estkAnglePrint   DLL_Z estkAnglePrint;  // Распечатка угла вход-радианы
typedef CHR* DLL_E DLL_estkDegreePrint  (DBL);                                      EXT DLL_estkDegreePrint  DLL_Z estkDegreePrint; // Распечатка угла a-радианы
typedef INT  DLL_E DLL_estk_PrintKepler (FILE*,INT,DBL,estkGregorianDate*,estkSV*); EXT DLL_estk_PrintKepler DLL_Z estk_PrintKepler;// Печать кеплеровых элементов
typedef INT  DLL_E DLL_estkOpenFile     (FILE**,CHR*,CHR*);                         EXT DLL_estkOpenFile     DLL_Z estkOpenFile;    // Открытие файла в адресном пространстве библиотеки
typedef VOI  DLL_E DLL_estkCloseFile    (FILE**);                                   EXT DLL_estkCloseFile    DLL_Z estkCloseFile;   // Закрытие файла в адресном пространстве библиотеки

typedef CHR* DLL_E DLL_estkVersion   (VOI);   EXT DLL_estkVersion   DLL_Z estkVersion;   // Версия библиотеки ESTK
typedef UCH* DLL_E DLL_estkWinToDos  (UCH*);  EXT DLL_estkWinToDos  DLL_Z estkWinToDos;  // Перевод строки из кодировки Windows в Dos
typedef INT  DLL_E DLL_estk_filesize (FILE*); EXT DLL_estk_filesize DLL_Z estk_filesize; // Возвращает размер в байтах

typedef VOI DLL_E DLL_estk_GPSEphemeris2gpsRinexEphemeris     (estkGPSEphemeris*       ,estk_rnx_EphemerisGPS*);        EXT DLL_estk_GPSEphemeris2gpsRinexEphemeris     DLL_Z estk_GPSEphemeris2gpsRinexEphemeris;
typedef VOI DLL_E DLL_estk_gpsRinexEphemeris2GPSEphemeris     (estk_rnx_EphemerisGPS*  ,estkGPSEphemeris*);             EXT DLL_estk_gpsRinexEphemeris2GPSEphemeris     DLL_Z estk_gpsRinexEphemeris2GPSEphemeris;
typedef VOI DLL_E DLL_estk_GLNEphemeris2glnRinexEphemeris     (estkGLNEphemeris*       ,estk_rnx_EphemerisGLN*,DBL*);   EXT DLL_estk_GLNEphemeris2glnRinexEphemeris     DLL_Z estk_GLNEphemeris2glnRinexEphemeris;
typedef VOI DLL_E DLL_estk_glnRinexEphemeris2GLNEphemeris     (estk_rnx_EphemerisGLN*  ,DBL*,estkGLNEphemeris*);        EXT DLL_estk_glnRinexEphemeris2GLNEphemeris     DLL_Z estk_glnRinexEphemeris2GLNEphemeris;
typedef VOI DLL_E DLL_estk_GPSEphemeris2CompactEphemeris      (estkGPSEphemeris*       ,estkGPSCompactEphemeris*);      EXT DLL_estk_GPSEphemeris2CompactEphemeris      DLL_Z estk_GPSEphemeris2CompactEphemeris;
typedef VOI DLL_E DLL_estk_gpsRinexEphemeris2CompactEphemeris (estk_rnx_EphemerisGPS*  ,estkGPSCompactEphemeris*);      EXT DLL_estk_gpsRinexEphemeris2CompactEphemeris DLL_Z estk_gpsRinexEphemeris2CompactEphemeris;
typedef VOI DLL_E DLL_estk_CompactEphemeris2GPSEphemeris      (estkGPSCompactEphemeris*,estkGPSEphemeris*);             EXT DLL_estk_CompactEphemeris2GPSEphemeris      DLL_Z estk_CompactEphemeris2GPSEphemeris;
typedef VOI DLL_E DLL_estk_gpsCompactEphemeris2RinexEphemeris (estkGPSCompactEphemeris*,estk_rnx_EphemerisGPS*);        EXT DLL_estk_gpsCompactEphemeris2RinexEphemeris DLL_Z estk_gpsCompactEphemeris2RinexEphemeris;
typedef VOI DLL_E DLL_estk_GLNEphemeris2CompactEphemeris      (estkGLNEphemeris*       ,estkGLNCompactEphemeris*);      EXT DLL_estk_GLNEphemeris2CompactEphemeris      DLL_Z estk_GLNEphemeris2CompactEphemeris;
typedef VOI DLL_E DLL_estk_glnRinexEphemeris2CompactEphemeris (estk_rnx_EphemerisGLN*  ,DBL*,estkGLNCompactEphemeris*); EXT DLL_estk_glnRinexEphemeris2CompactEphemeris DLL_Z estk_glnRinexEphemeris2CompactEphemeris;
typedef VOI DLL_E DLL_estk_CompactEphemeris2GLNEphemeris      (estkGLNCompactEphemeris*,estkGLNEphemeris*);             EXT DLL_estk_CompactEphemeris2GLNEphemeris      DLL_Z estk_CompactEphemeris2GLNEphemeris;
typedef VOI DLL_E DLL_estk_glnCompactEphemeris2RinexEphemeris (estkGLNCompactEphemeris*,estk_rnx_EphemerisGLN*,DBL*);   EXT DLL_estk_glnCompactEphemeris2RinexEphemeris DLL_Z estk_glnCompactEphemeris2RinexEphemeris;
typedef INT DLL_E DLL_estk_rnx_read_Ephemeris_gps             (FILE*,estk_rnx_EphemerisGPS*,DBL);                       EXT DLL_estk_rnx_read_Ephemeris_gps             DLL_Z estk_rnx_read_Ephemeris_gps;
typedef INT DLL_E DLL_estk_rnx_read_Ephemeris_gln             (FILE*,estk_rnx_EphemerisGLN*);                           EXT DLL_estk_rnx_read_Ephemeris_gln             DLL_Z estk_rnx_read_Ephemeris_gln;
typedef VOI DLL_E DLL_estk_gpsEpochCompactEphemeris           (estkGPSCompactEphemeris*,estkGPSDate*);                  EXT DLL_estk_gpsEpochCompactEphemeris           DLL_Z estk_gpsEpochCompactEphemeris;           // Дата GPS
typedef VOI DLL_E DLL_estk_glnEpochCompactEphemeris           (estkGLNCompactEphemeris*,estkGregorianDate*);            EXT DLL_estk_glnEpochCompactEphemeris           DLL_Z estk_glnEpochCompactEphemeris;           // Дата UTCSU
typedef VOI DLL_E DLL_estk_GLNAlmanac2CompactAlmanac          (estkGLNAlmanac*,estkGLNCompactAlmanac*);                 EXT DLL_estk_GLNAlmanac2CompactAlmanac          DLL_Z estk_GLNAlmanac2CompactAlmanac;
typedef VOI DLL_E DLL_estk_CompactAlmanac2GLNAlmanac          (estkGLNCompactAlmanac*,estkGLNAlmanac*);                 EXT DLL_estk_CompactAlmanac2GLNAlmanac          DLL_Z estk_CompactAlmanac2GLNAlmanac;
typedef VOI DLL_E DLL_estk_GPSAlmanac2CompactAlmanac          (estkGPSAlmanac*,estkGPSCompactAlmanac*);                 EXT DLL_estk_GPSAlmanac2CompactAlmanac          DLL_Z estk_GPSAlmanac2CompactAlmanac;
typedef VOI DLL_E DLL_estk_CompactAlmanac2GPSAlmanac          (estkGPSCompactAlmanac*,estkGPSAlmanac*);                 EXT DLL_estk_CompactAlmanac2GPSAlmanac          DLL_Z estk_CompactAlmanac2GPSAlmanac;

typedef DBL DLL_E DLL_estk_msise_mod  (DBL,DBL); EXT DLL_estk_msise_mod  DLL_Z estk_msise_mod;
typedef DBL DLL_E DLL_estk_msise_lg10 (DBL);     EXT DLL_estk_msise_lg10 DLL_Z estk_msise_lg10;

typedef VOI DLL_E DLL_estk_gpscode_Page         (estkGPSDate*,INT*,INT*,INT*,INT*);                                        EXT DLL_estk_gpscode_Page         DLL_Z estk_gpscode_Page;
typedef VOI DLL_E DLL_estk_gpscode_Parity       (INT*);                                                                    EXT DLL_estk_gpscode_Parity       DLL_Z estk_gpscode_Parity;
typedef VOI DLL_E DLL_estk_gpscode_Parity300    (INT*);                                                                    EXT DLL_estk_gpscode_Parity300    DLL_Z estk_gpscode_Parity300;
typedef VOI DLL_E DLL_estk_gpscode_Page1        (INT*,INT,INT,estkGPSCompactEphemeris*);                                   EXT DLL_estk_gpscode_Page1        DLL_Z estk_gpscode_Page1;      // ICD-GPS-200c p.67
typedef VOI DLL_E DLL_estk_gpscode_Page2        (INT*,INT,estkGPSCompactEphemeris*);                                       EXT DLL_estk_gpscode_Page2        DLL_Z estk_gpscode_Page2;      // ICD-GPS-200c p.68
typedef VOI DLL_E DLL_estk_gpscode_Page3        (INT*,INT,estkGPSCompactEphemeris*);                                       EXT DLL_estk_gpscode_Page3        DLL_Z estk_gpscode_Page3;      // ICD-GPS-200c p.69
typedef VOI DLL_E DLL_estk_gpscode_Page4        (INT*,INT,estkGPSCompactAlmanac*,estkGPSCompactClock*,estkCompactGPSION*); EXT DLL_estk_gpscode_Page4        DLL_Z estk_gpscode_Page4;      // ICD-GPS-200c p.72..76a
typedef VOI DLL_E DLL_estk_gpscode_Page5        (INT*,INT,estkGPSCompactAlmanac*);                                         EXT DLL_estk_gpscode_Page5        DLL_Z estk_gpscode_Page5;      // ICD-GPS-200c p.70..71
typedef VOI DLL_E DLL_estk_gpscode_PutBit       (UNT*,INT,INT);                                                            EXT DLL_estk_gpscode_PutBit       DLL_Z estk_gpscode_PutBit;
typedef INT DLL_E DLL_estk_gpscode_GetBit       (UNT*,INT);                                                                EXT DLL_estk_gpscode_GetBit       DLL_Z estk_gpscode_GetBit;
typedef VOI DLL_E DLL_estk_glncode_CadrString   (estkGLNDate*,INT*,INT*,INT*,INT*,INT*);                                   EXT DLL_estk_glncode_CadrString   DLL_Z estk_glncode_CadrString;
typedef VOI DLL_E DLL_estk_glncode_String1      (INT*,INT,INT,INT,estkGLNCompactEphemeris*);                               EXT DLL_estk_glncode_String1      DLL_Z estk_glncode_String1;
typedef VOI DLL_E DLL_estk_glncode_String2      (INT*,estkGLNCompactEphemeris*);                                           EXT DLL_estk_glncode_String2      DLL_Z estk_glncode_String2;
typedef VOI DLL_E DLL_estk_glncode_String3      (INT*,estkGLNCompactEphemeris*,INT);                                       EXT DLL_estk_glncode_String3      DLL_Z estk_glncode_String3;
typedef VOI DLL_E DLL_estk_glncode_String4      (INT*,estkGLNCompactEphemeris*);                                           EXT DLL_estk_glncode_String4      DLL_Z estk_glncode_String4;
typedef VOI DLL_E DLL_estk_glncode_String5      (INT*,estkGLNCompactEphemeris*,estkGLNDate*);                              EXT DLL_estk_glncode_String5      DLL_Z estk_glncode_String5;
typedef VOI DLL_E DLL_estk_glncode_String6      (INT*,estkGLNCompactAlmanac*);                                             EXT DLL_estk_glncode_String6      DLL_Z estk_glncode_String6;
typedef VOI DLL_E DLL_estk_glncode_String7      (INT*,estkGLNCompactAlmanac*,estkGLNCompactEphemeris*);                    EXT DLL_estk_glncode_String7      DLL_Z estk_glncode_String7;
typedef VOI DLL_E DLL_estk_glncode_String6_1    (INT*);                                                                    EXT DLL_estk_glncode_String6_1    DLL_Z estk_glncode_String6_1;
typedef VOI DLL_E DLL_estk_glncode_String7_1    (INT*,estkGLNCompactEphemeris*);                                           EXT DLL_estk_glncode_String7_1    DLL_Z estk_glncode_String7_1;
typedef INT DLL_E DLL_estk_glncode_Check_Sums   (INT,INT*);                                                                EXT DLL_estk_glncode_Check_Sums   DLL_Z estk_glncode_Check_Sums;
typedef SNT DLL_E DLL_estk_glncode_ParityWord16 (SNT);                                                                     EXT DLL_estk_glncode_ParityWord16 DLL_Z estk_glncode_ParityWord16;
typedef VOI DLL_E DLL_estk_glncode_PutBit       (UNT*,INT,INT);                                                            EXT DLL_estk_glncode_PutBit       DLL_Z estk_glncode_PutBit;
typedef INT DLL_E DLL_estk_glncode_GetBit       (UNT*,INT);                                                                EXT DLL_estk_glncode_GetBit       DLL_Z estk_glncode_GetBit;
typedef VOI DLL_E DLL_estk_glncode_Codebit20    (INT,INT*,UNT*,INT*);                                                      EXT DLL_estk_glncode_Codebit20    DLL_Z estk_glncode_Codebit20;

typedef INT DLL_E DLL_estk_gpscode_CreateCadr (estkGPSDate*,estkGPSCompactAlmanac*,estkGPSCompactEphemeris*,estkGPSCompactClock*,estkCompactGPSION*,INT*); EXT DLL_estk_gpscode_CreateCadr DLL_Z estk_gpscode_CreateCadr;
typedef INT DLL_E DLL_estk_glncode_CreateCadr (estkGLNDate*,estkGLNCompactAlmanac*,estkGLNCompactEphemeris*,INT*);                                         EXT DLL_estk_glncode_CreateCadr DLL_Z estk_glncode_CreateCadr;

typedef VOI DLL_E DLL_estk_glncode_CreateSuperCadr (estkGLNDate*,estkGLNDate*,estkGLNCompactAlmanac*,estkGLNCompactEphemeris*,UNT*);                                         EXT DLL_estk_glncode_CreateSuperCadr DLL_Z estk_glncode_CreateSuperCadr;
typedef VOI DLL_E DLL_estk_gpscode_CreateSuperCadr (estkGPSDate*,estkGPSDate*,estkGPSCompactAlmanac*,estkGPSCompactEphemeris*,estkGPSCompactClock*,estkCompactGPSION*,UNT*); EXT DLL_estk_gpscode_CreateSuperCadr DLL_Z estk_gpscode_CreateSuperCadr;
typedef VOI DLL_E DLL_estk_gpscode_PutGPSAlmanac2Subframe(INT*,estkGPSCompactAlmanac*); EXT DLL_estk_gpscode_PutGPSAlmanac2Subframe DLL_Z estk_gpscode_PutGPSAlmanac2Subframe;

typedef INT DLL_E DLL_estk_TestViewHKAFromEarth(estkSV*,estkSV*);                                                                        EXT DLL_estk_TestViewHKAFromEarth DLL_Z estk_TestViewHKAFromEarth;  // Тест на затенение сигнала землей
typedef INT DLL_E DLL_estk_TestViewHKADiagramm (estkSV*,estkSV*,INT);                                                                    EXT DLL_estk_TestViewHKADiagramm  DLL_Z estk_TestViewHKADiagramm;   // Проверка на диаграмму напр НКА
typedef VOI DLL_E DLL_estk_LightEquation       (VOI*,INT,estkGregorianDate*,estkGLNClock*,estkGPSClock*,estkSV*,estkGregorianDate*,DBL*,DBL*,DBL*,DBL *);            EXT DLL_estk_LightEquation        DLL_Z estk_LightEquation;         // Решение светового уравнения для НКА
typedef VOI DLL_E DLL_estk_getMatrCKIP2WGS84   (INT,estkSV*,DBL*);                                                                       EXT DLL_estk_getMatrCKIP2WGS84    DLL_Z estk_getMatrCKIP2WGS84;     // из СК ИПа (Север - Зенит - Восток) в ГСК
typedef VOI DLL_E DLL_estk_AZ_GAMMA_R_V_A      (INT,estkSV*,estkSV*,DBL*,DBL*,DBL*,DBL*,DBL*);                                           EXT DLL_estk_AZ_GAMMA_R_V_A       DLL_Z estk_AZ_GAMMA_R_V_A;        // Расчет угла места, азиму., дальн. и скор.
typedef INT DLL_E DLL_estk_LightEquation_KA_IP (estkIntegra*,estkGregorianDate*,estkSV*,DBL*,DBL*,DBL*,DBL*,DBL*,estkGregorianDate*,estkSV*); EXT DLL_estk_LightEquation_KA_IP  DLL_Z estk_LightEquation_KA_IP;   // свет. ур.:  КА - излучает, ИП - принимает
typedef INT DLL_E DLL_estk_LightEquation_IP_KA (estkIntegra*,estkGregorianDate*,estkSV*,DBL*,DBL*,DBL*,DBL*,DBL*,estkGregorianDate*,estkSV*); EXT DLL_estk_LightEquation_IP_KA  DLL_Z estk_LightEquation_IP_KA;   // свет. ур.:  ИП - излучает, КА - принимает

typedef CHR* DLL_E DLL_estkSubstr (CHR*,INT,INT); EXT DLL_estkSubstr DLL_Z estkSubstr;

typedef INT DLL_E DLL_estk_KAMA_ReadFromFile  (CHR*,estkKAMA*,INT);                                 EXT DLL_estk_KAMA_ReadFromFile  DLL_Z estk_KAMA_ReadFromFile; // Чтение бинарного файла измерений РТС КАМА-А и КАМА-Н
typedef INT DLL_E DLL_estk_KAMA_WriteToFile   (CHR*,estkKAMA*,INT);                                 EXT DLL_estk_KAMA_WriteToFile   DLL_Z estk_KAMA_WriteToFile;  // Запись бинарного файла измерений РТС КАМА-А и КАМА-Н
typedef INT DLL_E DLL_estk_KAMA2INTR          (estkKAMA*,estkKAMAINTR*,estkGregorianDate*);         EXT DLL_estk_KAMA2INTR          DLL_Z estk_KAMA2INTR;         // Конвертация измерений и привязка их к конкретной дате
typedef INT DLL_E DLL_estk_INTR2KAMA          (estkKAMAINTR*,estkKAMA*);                            EXT DLL_estk_INTR2KAMA          DLL_Z estk_INTR2KAMA;         // Конвертация измерений и привязка их к конкретной дате
typedef INT DLL_E DLL_estk_KAMAINTR_Write     (CHR*,estkKAMAINTR*);                                 EXT DLL_estk_KAMAINTR_Write     DLL_Z estk_KAMAINTR_Write;    // Печать измерений КАМА в текстовый формат
typedef INT DLL_E DLL_estk_KAMAINTR_Read      (CHR*,estkKAMAINTR*);                                 EXT DLL_estk_KAMAINTR_Read      DLL_Z estk_KAMAINTR_Read;     // Чтение измерений КАМА из текстового формата
typedef VOI DLL_E DLL_estk_KAMAINTR_Monot     (estkKAMAINTR*);                                      EXT DLL_estk_KAMAINTR_Monot     DLL_Z estk_KAMAINTR_Monot;    // Упорядочивание и исправление повтор
typedef INT DLL_E DLL_estk_KAMAINTR_Statistic (estkKAMAINTR*,estkNU*,estkKAMASTAT*,FILE*,INT);      EXT DLL_estk_KAMAINTR_Statistic DLL_Z estk_KAMAINTR_Statistic;// Статистика по измерениям, находит Зону!!!!!
typedef VOI DLL_E DLL_estk_KAMA_StatMas       (DBL*,DBL*,INT,DBL*,DBL*,DBL*,DBL*,DBL*,DBL*,DBL*);   EXT DLL_estk_KAMA_StatMas       DLL_Z estk_KAMA_StatMas;      // Статистика
typedef INT DLL_E DLL_estk_KAMA_PrintKIAM     (CHR*,estkKAMAINTR*,CHR*,CHR*);                       EXT DLL_estk_KAMA_PrintKIAM     DLL_Z estk_KAMA_PrintKIAM;    // Печать измерений КАМА в формат для обработки
typedef INT DLL_E DLL_estk_KAMAINTR_PrintNev  (estkKAMAINTR*,FILE*,INT);                            EXT DLL_estk_KAMAINTR_PrintNev  DLL_Z estk_KAMAINTR_PrintNev; // Печать невязок по конкретному типу измерений
typedef INT DLL_E DLL_estk_KAMAINTR_Nev       (estkKAMAINTR*,estkNU*,INT);                          EXT DLL_estk_KAMAINTR_Nev       DLL_Z estk_KAMAINTR_Nev;      // Вычисление невязки
typedef INT DLL_E DLL_estk_KAMAINTR_BreakGST  (estkKAMAINTR*,INT,INT);                              EXT DLL_estk_KAMAINTR_BreakGST  DLL_Z estk_KAMAINTR_BreakGST; // Отбраковка измерений определенного типа по гистограмме
typedef DBL DLL_E DLL_estk_KAMA_Func_V        (estkKAMAINTR*,estkNU*);                              EXT DLL_estk_KAMA_Func_V        DLL_Z estk_KAMA_Func_V;       // Значение функционала при сходимости по скоростям
typedef DBL DLL_E DLL_estk_KAMA_Func_R        (estkKAMAINTR*,estkNU*);                              EXT DLL_estk_KAMA_Func_R        DLL_Z estk_KAMA_Func_R;       // Значение функционала при сходимости по дальности
typedef INT DLL_E DLL_estk_KAMA_Improve       (estkKAMAINTR*,estkNU*,DBL f(estkKAMAINTR*,estkNU*)); EXT DLL_estk_KAMA_Improve       DLL_Z estk_KAMA_Improve;      // Уточнение НУ по скоростям

typedef INT DLL_E DLL_estk_FORM_Write           (CHR*,estkFORM*); EXT DLL_estk_FORM_Write           DLL_Z estk_FORM_Write;                                        //Печать измерений
typedef INT DLL_E DLL_estk_FORM_Read            (CHR*,estkFORM*); EXT DLL_estk_FORM_Read            DLL_Z estk_FORM_Read;                                         //Чтение измерений
typedef VOI DLL_E DLL_estk_FORM_Monot           (estkFORM*);      EXT DLL_estk_FORM_Monot           DLL_Z estk_FORM_Monot;                                        //Упорядочивание и убор повторов
typedef INT DLL_E DLL_estk_FORM100_ReadFromFile (CHR*,estkFORM*); EXT DLL_estk_FORM100_ReadFromFile DLL_Z estk_FORM100_ReadFromFile;                               //Чтение формуляра 100 (вектора АСН)
typedef INT DLL_E DLL_estk_FORM43_ReadFromFile  (CHR*,estkFORM*); EXT DLL_estk_FORM43_ReadFromFile  DLL_Z estk_FORM43_ReadFromFile;                                //Чтение формуляра 43  (вектора гироплатформы)

#ifdef __cplusplus
   }
#endif

#endif

