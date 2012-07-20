#ifdef UNICODE
#undef UNICODE
#endif

#include <windows.h>
#include "estk.h"

DLL_estkInitTable                              DLL_Z estkInitTable;
DLL_estkTestInitTable                          DLL_Z estkTestInitTable;
DLL_estkInitTableTaiUtc                        DLL_Z estkInitTableTaiUtc;
DLL_estkInitTableFinals                        DLL_Z estkInitTableFinals;
DLL_estkInitGravField                          DLL_Z estkInitGravField;
DLL_estkInitJPLDE                              DLL_Z estkInitJPLDE;
DLL_estkInitIPMDE                              DLL_Z estkInitIPMDE;
DLL_estkInitSOLAR                              DLL_Z estkInitSOLAR;
DLL_estkClearTable                             DLL_Z estkClearTable;
DLL_estkClearTaiUtc                            DLL_Z estkClearTaiUtc;
DLL_estkClearFinals                            DLL_Z estkClearFinals;
DLL_estkClearGravField                         DLL_Z estkClearGravField;
DLL_estkFieldWriteForONBOARD                   DLL_Z estkFieldWriteForONBOARD;
DLL_estkClearJPLDE                             DLL_Z estkClearJPLDE;
DLL_estkClearSOLAR                             DLL_Z estkClearSOLAR;
DLL_estkClearIPMDE                             DLL_Z estkClearIPMDE;
DLL_estk_ipmReadNU                             DLL_Z estk_ipmReadNU;
DLL_estk_ipmWriteNU                            DLL_Z estk_ipmWriteNU;
DLL_estk_ipmReadNU_Universal                   DLL_Z estk_ipmReadNU_Universal;
DLL_estk_ipmWriteNU_Universal                  DLL_Z estk_ipmWriteNU_Universal;
DLL_estk_NURead_Universal                      DLL_Z estk_NURead_Universal;
DLL_estk_NUWrite_Universal                     DLL_Z estk_NUWrite_Universal;
DLL_estk_NURead                                DLL_Z estk_NURead;
DLL_estk_NUWrite                               DLL_Z estk_NUWrite;
DLL_estkTchebPosVel                            DLL_Z estkTchebPosVel;
DLL_estkJPLDE2IPMDE                            DLL_Z estkJPLDE2IPMDE;
DLL_estkIPMDEWrite                             DLL_Z estkIPMDEWrite;
DLL_estkPlanetGEO                              DLL_Z estkPlanetGEO;
DLL_estkAllPlanetGEO                           DLL_Z estkAllPlanetGEO;
DLL_estkExecPlanet                             DLL_Z estkExecPlanet;
DLL_estkExecPlanetSystem                       DLL_Z estkExecPlanetSystem;
DLL_estkAstroPlanetPosVel                      DLL_Z estkAstroPlanetPosVel;
DLL_estkJPLPlanetPosVel                        DLL_Z estkJPLPlanetPosVel;
DLL_estkIPMPlanetPosVel                        DLL_Z estkIPMPlanetPosVel;
DLL_estkPlanetFieldAcc                         DLL_Z estkPlanetFieldAcc;
DLL_estkNorm2Unnorm                            DLL_Z estkNorm2Unnorm;
DLL_estkUnnorm2Norm                            DLL_Z estkUnnorm2Norm;
DLL_estkGravModel_R                            DLL_Z estkGravModel_R;
DLL_estkGravModel_MU                           DLL_Z estkGravModel_MU;
DLL_estkGravModel_CR                           DLL_Z estkGravModel_CR;
DLL_estk_MU_DE                                 DLL_Z estk_MU_DE;
DLL_estk_R_DE                                  DLL_Z estk_R_DE;
DLL_estk_EMRAT_DE                              DLL_Z estk_EMRAT_DE;
DLL_estk_AU_DE                                 DLL_Z estk_AU_DE;
DLL_estk_MU_DE_fromtable                       DLL_Z estk_MU_DE_fromtable;
DLL_estk_R_DE_fromtable                        DLL_Z estk_R_DE_fromtable;
DLL_estk_Omega                                 DLL_Z estk_Omega;
DLL_estkGetMatrixJ2000ToGRH                    DLL_Z estkGetMatrixJ2000ToGRH;
DLL_estkGetMatrixGRHToJ2000                    DLL_Z estkGetMatrixGRHToJ2000;
DLL_estkExtendMatrixJ2000ToGRH                 DLL_Z estkExtendMatrixJ2000ToGRH;
DLL_estkExtendMatrixGRHToJ2000                 DLL_Z estkExtendMatrixGRHToJ2000;
DLL_estkJ2000ToGRH                             DLL_Z estkJ2000ToGRH;
DLL_estkGRHToJ2000                             DLL_Z estkGRHToJ2000;
DLL_estkTEMEToJ2000                            DLL_Z estkTEMEToJ2000;
DLL_estkJ2000ToTEME                            DLL_Z estkJ2000ToTEME;
DLL_estkFIXToJ2000                             DLL_Z estkFIXToJ2000;
DLL_estkJ2000ToFIX                             DLL_Z estkJ2000ToFIX;
DLL_estkRotateJ2000ToGRH                       DLL_Z estkRotateJ2000ToGRH;
DLL_estkRotateGRHToJ2000                       DLL_Z estkRotateGRHToJ2000;
DLL_estkGetMatrix_N_M                          DLL_Z estkGetMatrix_N_M;
DLL_estkGetMatrixTEMEToJ2000                   DLL_Z estkGetMatrixTEMEToJ2000;
DLL_estkGetMatrixJ2000ToTEME                   DLL_Z estkGetMatrixJ2000ToTEME;
DLL_estkGetMatrXYZ2RNB                         DLL_Z estkGetMatrXYZ2RNB;
DLL_estk_iau_pmat76                            DLL_Z estk_iau_pmat76;
DLL_estk_iau_Ecliptic1980                      DLL_Z estk_iau_Ecliptic1980;
DLL_estkExtendMatrixJ2000ToTEME                DLL_Z estkExtendMatrixJ2000ToTEME;
DLL_estkExtendMatrixTEMEToJ2000                DLL_Z estkExtendMatrixTEMEToJ2000;
DLL_estkModDiffSV                              DLL_Z estkModDiffSV;
DLL_estkScalSV                                 DLL_Z estkScalSV;
DLL_estkModSV                                  DLL_Z estkModSV;
DLL_estkNegSV                                  DLL_Z estkNegSV;
DLL_estkDiffSV                                 DLL_Z estkDiffSV;
DLL_estkAddSV                                  DLL_Z estkAddSV;
DLL_estkCoefMultSV                             DLL_Z estkCoefMultSV;
DLL_estkVecMd                                  DLL_Z estkVecMd;
DLL_estkVecAdd                                 DLL_Z estkVecAdd;
DLL_estkVecDif                                 DLL_Z estkVecDif;
DLL_estkScal                                   DLL_Z estkScal;
DLL_estkMod                                    DLL_Z estkMod;
DLL_estkNorm                                   DLL_Z estkNorm;
DLL_estkVecMul                                 DLL_Z estkVecMul;
DLL_estkCosa                                   DLL_Z estkCosa;
DLL_estkDmod                                   DLL_Z estkDmod;
DLL_estkAnp                                    DLL_Z estkAnp;
DLL_estkAnpm                                   DLL_Z estkAnpm;
DLL_estkAcose                                  DLL_Z estkAcose;
DLL_estkCross                                  DLL_Z estkCross;
DLL_estkUnitv                                  DLL_Z estkUnitv;
DLL_estkMatrixMul                              DLL_Z estkMatrixMul;
DLL_estkTransp                                 DLL_Z estkTransp;
DLL_estkTranspAB                               DLL_Z estkTranspAB;
DLL_estkGauss                                  DLL_Z estkGauss;
DLL_estkInvMatrixGauss                         DLL_Z estkInvMatrixGauss;
DLL_estk_MHK_fi                                DLL_Z estk_MHK_fi;
DLL_estk_MHK                                   DLL_Z estk_MHK;
DLL_estk_inv_mat_svdz                          DLL_Z estk_inv_mat_svdz;
DLL_estk_pinv_mat_svdz                         DLL_Z estk_pinv_mat_svdz;
DLL_estkYear                                   DLL_Z estkYear;
DLL_estkMonth                                  DLL_Z estkMonth;
DLL_estkDay                                    DLL_Z estkDay;
DLL_estkHour                                   DLL_Z estkHour;
DLL_estkMin                                    DLL_Z estkMin;
DLL_estkSec                                    DLL_Z estkSec;
DLL_estkDSec                                   DLL_Z estkDSec;
DLL_estkGregorianDateToJulianDate              DLL_Z estkGregorianDateToJulianDate;
DLL_estkJulianDateToGregorianDate              DLL_Z estkJulianDateToGregorianDate;
DLL_estkFullJulianDateToJulianDate             DLL_Z estkFullJulianDateToJulianDate;
DLL_estkFullJulianDate                         DLL_Z estkFullJulianDate;
DLL_estkE2000JulianDate                        DLL_Z estkE2000JulianDate;
DLL_estkE1950JulianDate                        DLL_Z estkE1950JulianDate;
DLL_estkMJDJulianDate                          DLL_Z estkMJDJulianDate;
DLL_estkTAIminusUTC                            DLL_Z estkTAIminusUTC;
DLL_estkDeltaBetweenUTC                        DLL_Z estkDeltaBetweenUTC;
DLL_estkUTCSU2UTC                              DLL_Z estkUTCSU2UTC;
DLL_estkUTC2UTCSU                              DLL_Z estkUTC2UTCSU;
DLL_estkAddTAISecToUTC                         DLL_Z estkAddTAISecToUTC;
DLL_estkLeapGPS                                DLL_Z estkLeapGPS;
DLL_estkDate2Jd                                DLL_Z estkDate2Jd;
DLL_estkJd2Date                                DLL_Z estkJd2Date;
DLL_estkLastBigYear                            DLL_Z estkLastBigYear;
DLL_estkNA                                     DLL_Z estkNA;
DLL_estkN4                                     DLL_Z estkN4;
DLL_estkDayOfYear                              DLL_Z estkDayOfYear;
DLL_estk_iau_gstime1980                        DLL_Z estk_iau_gstime1980;
DLL_estkUTC2JulianDate                         DLL_Z estkUTC2JulianDate;
DLL_estk_iau_getNorthPole                      DLL_Z estk_iau_getNorthPole;
DLL_estkGPSZeroDate                            DLL_Z estkGPSZeroDate;
DLL_estkGLNZeroDate                            DLL_Z estkGLNZeroDate;
DLL_estk_atm_ro                                DLL_Z estk_atm_ro;
DLL_estk_SunNormVectorWGS84                    DLL_Z estk_SunNormVectorWGS84;
DLL_estk_atm_Get_F0_SunIndex                   DLL_Z estk_atm_Get_F0_SunIndex;
DLL_estk_atm_GetFixedSunIndex                  DLL_Z estk_atm_GetFixedSunIndex;
DLL_estk_atm_GetTableSunIndex                  DLL_Z estk_atm_GetTableSunIndex;
DLL_estk_atm_GetAcc                            DLL_Z estk_atm_GetAcc;
DLL_estk_roa1977                               DLL_Z estk_roa1977;
DLL_estk_roa1981                               DLL_Z estk_roa1981;
DLL_estk_roaMSISE                              DLL_Z estk_roaMSISE;
DLL_estk_roMars                                DLL_Z estk_roMars;
DLL_estk_msise_gtd                             DLL_Z estk_msise_gtd;
DLL_estkInitForec                              DLL_Z estkInitForec;
DLL_estkExecForec                              DLL_Z estkExecForec;
DLL_estkPredictMatrix                          DLL_Z estkPredictMatrix;
DLL_estkuplan                                  DLL_Z estkuplan;
DLL_estksunpr                                  DLL_Z estksunpr;
DLL_estkView                                   DLL_Z estkView;
DLL_estkvargr                                  DLL_Z estkvargr;
DLL_estk_drvatm                                DLL_Z estk_drvatm;
DLL_estk_drvgrav                               DLL_Z estk_drvgrav;
DLL_estk_Get_AccDU                             DLL_Z estk_Get_AccDU;
DLL_estkPlanetON                               DLL_Z estkPlanetON;
DLL_estkPlanetOFF                              DLL_Z estkPlanetOFF;
DLL_estk_SVToKepler                            DLL_Z estk_SVToKepler;
DLL_estk_SVFromKepler                          DLL_Z estk_SVFromKepler;
DLL_estk_SVToKeplerUniversal                   DLL_Z estk_SVToKeplerUniversal;
DLL_estk_SVFromKeplerUniversal                 DLL_Z estk_SVFromKeplerUniversal;
DLL_estk_InitKepler                            DLL_Z estk_InitKepler;
DLL_estk_InitKeplerUniversal                   DLL_Z estk_InitKeplerUniversal;
DLL_estk_InitHyperbolaKeplerUniversalOut       DLL_Z estk_InitHyperbolaKeplerUniversalOut;
DLL_estk_InitHyperbolaKeplerOut                DLL_Z estk_InitHyperbolaKeplerOut;
DLL_estk_InitHyperbolaKeplerUniversalIn        DLL_Z estk_InitHyperbolaKeplerUniversalIn;
DLL_estk_calc_dksi_eta_t                       DLL_Z estk_calc_dksi_eta_t;
DLL_estkLongitude                              DLL_Z estkLongitude;
DLL_estkLatitude                               DLL_Z estkLatitude;
DLL_estkHeight                                 DLL_Z estkHeight;
DLL_estkFLH2XYZ                                DLL_Z estkFLH2XYZ;
DLL_estkXYZ2FLH                                DLL_Z estkXYZ2FLH;
DLL_estkRightf                                 DLL_Z estkRightf;
DLL_estkRk8c                                   DLL_Z estkRk8c;
DLL_estkRuku4                                  DLL_Z estkRuku4;
DLL_estkRuku4step                              DLL_Z estkRuku4step;
DLL_estkShampineGordon                         DLL_Z estkShampineGordon;
DLL_estkShampineGordonStep                     DLL_Z estkShampineGordonStep;
DLL_estkShampineGordonIntrp                    DLL_Z estkShampineGordonIntrp;
DLL_estkDop853_InitStep                        DLL_Z estkDop853_InitStep;
DLL_estkDop853                                 DLL_Z estkDop853;
DLL_estkIPMDEWriteForONBOARD                   DLL_Z estkIPMDEWriteForONBOARD;
DLL_estk_glnReadAlmanacFromFile                DLL_Z estk_glnReadAlmanacFromFile;
DLL_estk_glnWriteAlmanacToFile                 DLL_Z estk_glnWriteAlmanacToFile;
DLL_estk_glnInitAlmanacFromFile                DLL_Z estk_glnInitAlmanacFromFile;
DLL_estk_glnOutAlmanacToFile                   DLL_Z estk_glnOutAlmanacToFile;
DLL_estk_glnSVFromAlmanac                      DLL_Z estk_glnSVFromAlmanac;
DLL_estk_gln2UniversalAlmanac                  DLL_Z estk_gln2UniversalAlmanac;
DLL_estk_glnSVFromEphemeris                    DLL_Z estk_glnSVFromEphemeris;
DLL_estkGLNrightf                              DLL_Z estkGLNrightf;
DLL_estk_glnCreateAlmanacFromSV                DLL_Z estk_glnCreateAlmanacFromSV;
DLL_estk_UniversalAlmanac2gln                  DLL_Z estk_UniversalAlmanac2gln;
DLL_estk_glnRoundingAlmanac                    DLL_Z estk_glnRoundingAlmanac;
DLL_estk_glnRoundingEphemeris                  DLL_Z estk_glnRoundingEphemeris;
DLL_estk_glnRoundingClock                      DLL_Z estk_glnRoundingClock;
DLL_estk_glnCreateAlmanac                      DLL_Z estk_glnCreateAlmanac;
DLL_estk_glnInitAlmanac                        DLL_Z estk_glnInitAlmanac;
DLL_estk_Almanac_gln2gps                       DLL_Z estk_Almanac_gln2gps;
DLL_estk_Almanac_gps2gln                       DLL_Z estk_Almanac_gps2gln;
DLL_estk_glnAddPeriodToAlmanac                 DLL_Z estk_glnAddPeriodToAlmanac;
DLL_estk_glnEpochAlmanac                       DLL_Z estk_glnEpochAlmanac;
DLL_estk_glnGetEphemerisEpoch                  DLL_Z estk_glnGetEphemerisEpoch;
DLL_estk_gpsReadAlmanacFromFile                DLL_Z estk_gpsReadAlmanacFromFile;
DLL_estk_gpsWriteAlmanacToFile                 DLL_Z estk_gpsWriteAlmanacToFile;
DLL_estk_gpsInitAlmanacFromFile                DLL_Z estk_gpsInitAlmanacFromFile;
DLL_estk_gpsOutAlmanacToFile                   DLL_Z estk_gpsOutAlmanacToFile;
DLL_estk_gpsSVFromAlmanac                      DLL_Z estk_gpsSVFromAlmanac;
DLL_estk_gps2UniversalAlmanac                  DLL_Z estk_gps2UniversalAlmanac;
DLL_estk_gpsSVFromEphemeris                    DLL_Z estk_gpsSVFromEphemeris;
DLL_estk_gpsAlmanacToa                         DLL_Z estk_gpsAlmanacToa;
DLL_estk_gpsCreateAlmanacFromSV                DLL_Z estk_gpsCreateAlmanacFromSV;
DLL_estk_UniversalAlmanac2gps                  DLL_Z estk_UniversalAlmanac2gps;
DLL_estk_gpsRoundingAlmanac                    DLL_Z estk_gpsRoundingAlmanac;
DLL_estk_gpsRoundingEphemeris                  DLL_Z estk_gpsRoundingEphemeris;
DLL_estk_gpsRoundingClock                      DLL_Z estk_gpsRoundingClock;
DLL_estk_gpsCreateAlmanac                      DLL_Z estk_gpsCreateAlmanac;
DLL_estk_gpsInitAlmanac                        DLL_Z estk_gpsInitAlmanac;
DLL_estk_gpsEpochAlmanac                       DLL_Z estk_gpsEpochAlmanac;
DLL_estk_gpsGetEphemerisEpoch                  DLL_Z estk_gpsGetEphemerisEpoch;
DLL_estk_glnInitUniversalAlmanacFromFile       DLL_Z estk_glnInitUniversalAlmanacFromFile;
DLL_estk_gpsInitUniversalAlmanacFromFile       DLL_Z estk_gpsInitUniversalAlmanacFromFile;
DLL_estk_glnImproveEphemeris                   DLL_Z estk_glnImproveEphemeris;
DLL_estk_gpsImproveEphemeris                   DLL_Z estk_gpsImproveEphemeris;
DLL_estk_SVFromUniversalAlmanac                DLL_Z estk_SVFromUniversalAlmanac;
DLL_estkCreateUniversalAlmanacFromSV           DLL_Z estkCreateUniversalAlmanacFromSV;
DLL_estk_GLN_ImproveAlmanac                    DLL_Z estk_GLN_ImproveAlmanac;
DLL_estk_GPS_ImproveAlmanac                    DLL_Z estk_GPS_ImproveAlmanac;
DLL_estkGLNClock2CompactGLNClock               DLL_Z estkGLNClock2CompactGLNClock;
DLL_estkGPSClock2CompactGPSClock               DLL_Z estkGPSClock2CompactGPSClock;
DLL_estkGPSION2CompactGPSION                   DLL_Z estkGPSION2CompactGPSION;
DLL_estk_rnx_read_obs                          DLL_Z estk_rnx_read_obs;
DLL_estk_rnx_read_head_obs                     DLL_Z estk_rnx_read_head_obs;
DLL_estk_rnx_write_obs                         DLL_Z estk_rnx_write_obs;
DLL_estk_rnx_write_head_obs                    DLL_Z estk_rnx_write_head_obs;
DLL_estk_rnx_write_meas                        DLL_Z estk_rnx_write_meas;
DLL_estk_rnx_read_meas                         DLL_Z estk_rnx_read_meas;
DLL_estk_rnx_read_gln                          DLL_Z estk_rnx_read_gln;
DLL_estk_rnx_write_gln                         DLL_Z estk_rnx_write_gln;
DLL_estk_rnx_write_head_gln                    DLL_Z estk_rnx_write_head_gln;
DLL_estk_rnx_write_Ephemeris_gln               DLL_Z estk_rnx_write_Ephemeris_gln;
DLL_estk_rnx_read_gps                          DLL_Z estk_rnx_read_gps;
DLL_estk_rnx_write_gps                         DLL_Z estk_rnx_write_gps;
DLL_estk_rnx_write_head_gps                    DLL_Z estk_rnx_write_head_gps;
DLL_estk_rnx_write_Ephemeris_gps               DLL_Z estk_rnx_write_Ephemeris_gps;
DLL_estk_rnx_destroy_gps                       DLL_Z estk_rnx_destroy_gps;
DLL_estk_rnx_destroy_gln                       DLL_Z estk_rnx_destroy_gln;
DLL_estk_rnx_destroy_obs                       DLL_Z estk_rnx_destroy_obs;
DLL_estk_rnx_read_head_gps                     DLL_Z estk_rnx_read_head_gps;
DLL_estk_rnx_read_head_gln                     DLL_Z estk_rnx_read_head_gln;
DLL_estk_rnxtoFORTRANFormat                    DLL_Z estk_rnxtoFORTRANFormat;
DLL_estk_tle_Read                              DLL_Z estk_tle_Read;
DLL_estk_tle_Write                             DLL_Z estk_tle_Write;
DLL_estk_tle_ExecSGP4_TEME                     DLL_Z estk_tle_ExecSGP4_TEME;
DLL_estk_tle_ExecSGP4_J2000                    DLL_Z estk_tle_ExecSGP4_J2000;
DLL_estk_tle_ExecSGP4_SV                       DLL_Z estk_tle_ExecSGP4_SV;
DLL_estk_tle_CreateFromSV                      DLL_Z estk_tle_CreateFromSV;
DLL_estkDbl2Int0                               DLL_Z estkDbl2Int0;
DLL_estkWarning                                DLL_Z estkWarning;
DLL_estkDPrint                                 DLL_Z estkDPrint;
DLL_estkDAYPrint                               DLL_Z estkDAYPrint;
DLL_estkTIMEPrint                              DLL_Z estkTIMEPrint;
DLL_estkAnglePrint                             DLL_Z estkAnglePrint;
DLL_estkDegreePrint                            DLL_Z estkDegreePrint;
DLL_estk_PrintKepler                           DLL_Z estk_PrintKepler;
DLL_estkVersion                                DLL_Z estkVersion;
DLL_estkWinToDos                               DLL_Z estkWinToDos;
DLL_estk_filesize                              DLL_Z estk_filesize;
DLL_estk_GPSEphemeris2gpsRinexEphemeris        DLL_Z estk_GPSEphemeris2gpsRinexEphemeris;
DLL_estk_gpsRinexEphemeris2GPSEphemeris        DLL_Z estk_gpsRinexEphemeris2GPSEphemeris;
DLL_estk_GLNEphemeris2glnRinexEphemeris        DLL_Z estk_GLNEphemeris2glnRinexEphemeris;
DLL_estk_glnRinexEphemeris2GLNEphemeris        DLL_Z estk_glnRinexEphemeris2GLNEphemeris;
DLL_estk_GPSEphemeris2CompactEphemeris         DLL_Z estk_GPSEphemeris2CompactEphemeris;
DLL_estk_gpsRinexEphemeris2CompactEphemeris    DLL_Z estk_gpsRinexEphemeris2CompactEphemeris;
DLL_estk_CompactEphemeris2GPSEphemeris         DLL_Z estk_CompactEphemeris2GPSEphemeris;
DLL_estk_gpsCompactEphemeris2RinexEphemeris    DLL_Z estk_gpsCompactEphemeris2RinexEphemeris;
DLL_estk_GLNEphemeris2CompactEphemeris         DLL_Z estk_GLNEphemeris2CompactEphemeris;
DLL_estk_glnRinexEphemeris2CompactEphemeris    DLL_Z estk_glnRinexEphemeris2CompactEphemeris;
DLL_estk_CompactEphemeris2GLNEphemeris         DLL_Z estk_CompactEphemeris2GLNEphemeris;
DLL_estk_glnCompactEphemeris2RinexEphemeris    DLL_Z estk_glnCompactEphemeris2RinexEphemeris;
DLL_estk_rnx_read_Ephemeris_gps                DLL_Z estk_rnx_read_Ephemeris_gps;
DLL_estk_rnx_read_Ephemeris_gln                DLL_Z estk_rnx_read_Ephemeris_gln;
DLL_estk_gpsEpochCompactEphemeris              DLL_Z estk_gpsEpochCompactEphemeris;
DLL_estk_glnEpochCompactEphemeris              DLL_Z estk_glnEpochCompactEphemeris;
DLL_estk_GLNAlmanac2CompactAlmanac             DLL_Z estk_GLNAlmanac2CompactAlmanac;
DLL_estk_CompactAlmanac2GLNAlmanac             DLL_Z estk_CompactAlmanac2GLNAlmanac;
DLL_estk_GPSAlmanac2CompactAlmanac             DLL_Z estk_GPSAlmanac2CompactAlmanac;
DLL_estk_CompactAlmanac2GPSAlmanac             DLL_Z estk_CompactAlmanac2GPSAlmanac;
DLL_estk_msise_mod                             DLL_Z estk_msise_mod;
DLL_estk_msise_lg10                            DLL_Z estk_msise_lg10;
DLL_estk_gpscode_Page                          DLL_Z estk_gpscode_Page;
DLL_estk_gpscode_Parity                        DLL_Z estk_gpscode_Parity;
DLL_estk_gpscode_Parity300                     DLL_Z estk_gpscode_Parity300;
DLL_estk_gpscode_Page1                         DLL_Z estk_gpscode_Page1;
DLL_estk_gpscode_Page2                         DLL_Z estk_gpscode_Page2;
DLL_estk_gpscode_Page3                         DLL_Z estk_gpscode_Page3;
DLL_estk_gpscode_Page4                         DLL_Z estk_gpscode_Page4;
DLL_estk_gpscode_Page5                         DLL_Z estk_gpscode_Page5;
DLL_estk_gpscode_PutBit                        DLL_Z estk_gpscode_PutBit;
DLL_estk_gpscode_GetBit                        DLL_Z estk_gpscode_GetBit;
DLL_estk_glncode_CadrString                    DLL_Z estk_glncode_CadrString;
DLL_estk_glncode_String1                       DLL_Z estk_glncode_String1;
DLL_estk_glncode_String2                       DLL_Z estk_glncode_String2;
DLL_estk_glncode_String3                       DLL_Z estk_glncode_String3;
DLL_estk_glncode_String4                       DLL_Z estk_glncode_String4;
DLL_estk_glncode_String5                       DLL_Z estk_glncode_String5;
DLL_estk_glncode_String6                       DLL_Z estk_glncode_String6;
DLL_estk_glncode_String7                       DLL_Z estk_glncode_String7;
DLL_estk_glncode_String6_1                     DLL_Z estk_glncode_String6_1;
DLL_estk_glncode_String7_1                     DLL_Z estk_glncode_String7_1;
DLL_estk_glncode_Check_Sums                    DLL_Z estk_glncode_Check_Sums;
DLL_estk_glncode_ParityWord16                  DLL_Z estk_glncode_ParityWord16;
DLL_estk_glncode_PutBit                        DLL_Z estk_glncode_PutBit;
DLL_estk_glncode_GetBit                        DLL_Z estk_glncode_GetBit;
DLL_estk_glncode_Codebit20                     DLL_Z estk_glncode_Codebit20;
DLL_estk_glncode_CreateSuperCadr               DLL_Z estk_glncode_CreateSuperCadr;
DLL_estk_gpscode_CreateSuperCadr               DLL_Z estk_gpscode_CreateSuperCadr;
DLL_estk_gpscode_PutGPSAlmanac2Subframe        DLL_Z estk_gpscode_PutGPSAlmanac2Subframe;
DLL_estk_TestViewHKAFromEarth                  DLL_Z estk_TestViewHKAFromEarth;
DLL_estk_TestViewHKADiagramm                   DLL_Z estk_TestViewHKADiagramm;
DLL_estk_LightEquation                         DLL_Z estk_LightEquation;
DLL_estk_getMatrCKIP2WGS84                     DLL_Z estk_getMatrCKIP2WGS84;
DLL_estk_LightEquation_KA_IP                   DLL_Z estk_LightEquation_KA_IP;
DLL_estk_LightEquation_IP_KA                   DLL_Z estk_LightEquation_IP_KA;
DLL_estkSubstr                                 DLL_Z estkSubstr;
DLL_estk_KAMA_ReadFromFile                     DLL_Z estk_KAMA_ReadFromFile;
DLL_estk_KAMA_WriteToFile                      DLL_Z estk_KAMA_WriteToFile;
DLL_estk_KAMA2INTR                             DLL_Z estk_KAMA2INTR;
DLL_estk_INTR2KAMA                             DLL_Z estk_INTR2KAMA;
DLL_estk_KAMAINTR_Write                        DLL_Z estk_KAMAINTR_Write;
DLL_estk_KAMAINTR_Read                         DLL_Z estk_KAMAINTR_Read;
DLL_estk_KAMAINTR_Monot                        DLL_Z estk_KAMAINTR_Monot;
DLL_estk_KAMAINTR_Statistic                    DLL_Z estk_KAMAINTR_Statistic;
DLL_estk_KAMA_StatMas                          DLL_Z estk_KAMA_StatMas;
DLL_estk_KAMA_PrintKIAM                        DLL_Z estk_KAMA_PrintKIAM;
DLL_estk_KAMAINTR_PrintNev                     DLL_Z estk_KAMAINTR_PrintNev;
DLL_estk_KAMAINTR_Nev                          DLL_Z estk_KAMAINTR_Nev;
DLL_estk_KAMAINTR_BreakGST                     DLL_Z estk_KAMAINTR_BreakGST;
DLL_estk_KAMA_Func_V                           DLL_Z estk_KAMA_Func_V;
DLL_estk_KAMA_Func_R                           DLL_Z estk_KAMA_Func_R;
DLL_estk_KAMA_Improve                          DLL_Z estk_KAMA_Improve;
DLL_estk_FORM_Write                            DLL_Z estk_FORM_Write;
DLL_estk_FORM_Read                             DLL_Z estk_FORM_Read;
DLL_estk_FORM_Monot                            DLL_Z estk_FORM_Monot;
DLL_estk_FORM100_ReadFromFile                  DLL_Z estk_FORM100_ReadFromFile;
DLL_estk_FORM43_ReadFromFile                   DLL_Z estk_FORM43_ReadFromFile;
DLL_estk_gpscode_CreateCadr                    DLL_Z estk_gpscode_CreateCadr;
DLL_estk_glncode_CreateCadr                    DLL_Z estk_glncode_CreateCadr;
DLL_estkTideMoonSun                            DLL_Z estkTideMoonSun;
DLL_estk_varsp                                 DLL_Z estk_varsp;
DLL_estk_AZ_GAMMA_R_V_A                        DLL_Z estk_AZ_GAMMA_R_V_A;
DLL_estkOpenFile                               DLL_Z estkOpenFile;
DLL_estkCloseFile                              DLL_Z estkCloseFile;
DLL_estk_UT1minusUTC_OFF                       DLL_Z estk_UT1minusUTC_OFF;
DLL_estk_Polus_OFF                             DLL_Z estk_Polus_OFF;
DLL_estk_TAIminusUTC_OFF                       DLL_Z estk_TAIminusUTC_OFF;
DLL_estk_UT1minusUTC_ON                        DLL_Z estk_UT1minusUTC_ON;
DLL_estk_Polus_ON                              DLL_Z estk_Polus_ON;
DLL_estk_TAIminusUTC_ON                        DLL_Z estk_TAIminusUTC_ON;
DLL_estk_GravDim                               DLL_Z estk_GravDim;
DLL_estkUTC2Quarter                            DLL_Z estkUTC2Quarter;
DLL_estk_glnB1B2KP                             DLL_Z estk_glnB1B2KP;
DLL_estkNextLeapGPS                            DLL_Z estkNextLeapGPS;
DLL_estkSetTAISecToQuarter                     DLL_Z estkSetTAISecToQuarter;
DLL_estkLastDate_TableTaiUtc                   DLL_Z estkLastDate_TableTaiUtc;
DLL_estkDeltaBetweenGLN                        DLL_Z estkDeltaBetweenGLN;
DLL_estkAddTAISecToGLN                         DLL_Z estkAddTAISecToGLN;
DLL_estkUTC2GLN                                DLL_Z estkUTC2GLN;
DLL_estkGLN2UTC                                DLL_Z estkGLN2UTC;
//DLL_estkDeltaBetweenGPS                        DLL_Z estkDeltaBetweenGPS;
//DLL_estkAddTAISecToGPS                         DLL_Z estkAddTAISecToGPS;
DLL_estkUTC2GPS                                DLL_Z estkUTC2GPS;
DLL_estkGPS2UTC                                DLL_Z estkGPS2UTC;

HINSTANCE estk_bc50_dll;

int estkdll_Init(char *dllname){
  // Загрузка DLL и адресов

  if((estk_bc50_dll=::LoadLibrary(dllname)) == NULL){
    if((estk_bc50_dll=::LoadLibrary("estk.dll")) == NULL){
      fprintf(stderr,"estk.dll is absent!"); return estkError;
    }
  }

  //Определяем адреса функций
  estkInitTable                                 = (DLL_estkInitTable                            *) ::GetProcAddress(estk_bc50_dll,"_estkInitTable");
  estkTestInitTable                             = (DLL_estkTestInitTable                        *) ::GetProcAddress(estk_bc50_dll,"_estkTestInitTable");
  estkInitTableTaiUtc                           = (DLL_estkInitTableTaiUtc                      *) ::GetProcAddress(estk_bc50_dll,"_estkInitTableTaiUtc");
  estkInitTableFinals                           = (DLL_estkInitTableFinals                      *) ::GetProcAddress(estk_bc50_dll,"_estkInitTableFinals");
  estkInitGravField                             = (DLL_estkInitGravField                        *) ::GetProcAddress(estk_bc50_dll,"_estkInitGravField");
  estkInitJPLDE                                 = (DLL_estkInitJPLDE                            *) ::GetProcAddress(estk_bc50_dll,"_estkInitJPLDE");
  estkInitIPMDE                                 = (DLL_estkInitIPMDE                            *) ::GetProcAddress(estk_bc50_dll,"_estkInitIPMDE");
  estkInitSOLAR                                 = (DLL_estkInitSOLAR                            *) ::GetProcAddress(estk_bc50_dll,"_estkInitSOLAR");
  estkClearTable                                = (DLL_estkClearTable                           *) ::GetProcAddress(estk_bc50_dll,"_estkClearTable");
  estkClearTaiUtc                               = (DLL_estkClearTaiUtc                          *) ::GetProcAddress(estk_bc50_dll,"_estkClearTaiUtc");
  estkClearFinals                               = (DLL_estkClearFinals                          *) ::GetProcAddress(estk_bc50_dll,"_estkClearFinals");
  estkClearGravField                            = (DLL_estkClearGravField                       *) ::GetProcAddress(estk_bc50_dll,"_estkClearGravField");
  estkFieldWriteForONBOARD                      = (DLL_estkFieldWriteForONBOARD                 *) ::GetProcAddress(estk_bc50_dll,"_estkFieldWriteForONBOARD");
  estkClearJPLDE                                = (DLL_estkClearJPLDE                           *) ::GetProcAddress(estk_bc50_dll,"_estkClearJPLDE");
  estkClearSOLAR                                = (DLL_estkClearSOLAR                           *) ::GetProcAddress(estk_bc50_dll,"_estkClearSOLAR");
  estkClearIPMDE                                = (DLL_estkClearIPMDE                           *) ::GetProcAddress(estk_bc50_dll,"_estkClearIPMDE");
  estk_ipmReadNU                                = (DLL_estk_ipmReadNU                           *) ::GetProcAddress(estk_bc50_dll,"_estk_ipmReadNU");
  estk_ipmWriteNU                               = (DLL_estk_ipmWriteNU                          *) ::GetProcAddress(estk_bc50_dll,"_estk_ipmWriteNU");
  estk_ipmReadNU_Universal                      = (DLL_estk_ipmReadNU_Universal                 *) ::GetProcAddress(estk_bc50_dll,"_estk_ipmReadNU_Universal");
  estk_ipmWriteNU_Universal                     = (DLL_estk_ipmWriteNU_Universal                *) ::GetProcAddress(estk_bc50_dll,"_estk_ipmWriteNU_Universal");
  estk_NURead_Universal                         = (DLL_estk_NURead_Universal                    *) ::GetProcAddress(estk_bc50_dll,"_estk_NURead_Universal");
  estk_NUWrite_Universal                        = (DLL_estk_NUWrite_Universal                   *) ::GetProcAddress(estk_bc50_dll,"_estk_NUWrite_Universal");
  estk_NURead                                   = (DLL_estk_NURead                              *) ::GetProcAddress(estk_bc50_dll,"_estk_NURead");
  estk_NUWrite                                  = (DLL_estk_NUWrite                             *) ::GetProcAddress(estk_bc50_dll,"_estk_NUWrite");
  estkTchebPosVel                               = (DLL_estkTchebPosVel                          *) ::GetProcAddress(estk_bc50_dll,"_estkTchebPosVel");
  estkJPLDE2IPMDE                               = (DLL_estkJPLDE2IPMDE                          *) ::GetProcAddress(estk_bc50_dll,"_estkJPLDE2IPMDE");
  estkIPMDEWriteForONBOARD                      = (DLL_estkIPMDEWriteForONBOARD                 *) ::GetProcAddress(estk_bc50_dll,"_estkIPMDEWriteForONBOARD");
  estkIPMDEWrite                                = (DLL_estkIPMDEWrite                           *) ::GetProcAddress(estk_bc50_dll,"_estkIPMDEWrite");
  estkPlanetGEO                                 = (DLL_estkPlanetGEO                            *) ::GetProcAddress(estk_bc50_dll,"_estkPlanetGEO");
  estkAllPlanetGEO                              = (DLL_estkAllPlanetGEO                         *) ::GetProcAddress(estk_bc50_dll,"_estkAllPlanetGEO");
  estkExecPlanet                                = (DLL_estkExecPlanet                           *) ::GetProcAddress(estk_bc50_dll,"_estkExecPlanet");
  estkExecPlanetSystem                          = (DLL_estkExecPlanetSystem                     *) ::GetProcAddress(estk_bc50_dll,"_estkExecPlanetSystem");
  estkAstroPlanetPosVel                         = (DLL_estkAstroPlanetPosVel                    *) ::GetProcAddress(estk_bc50_dll,"_estkAstroPlanetPosVel");
  estkJPLPlanetPosVel                           = (DLL_estkJPLPlanetPosVel                      *) ::GetProcAddress(estk_bc50_dll,"_estkJPLPlanetPosVel");
  estkIPMPlanetPosVel                           = (DLL_estkIPMPlanetPosVel                      *) ::GetProcAddress(estk_bc50_dll,"_estkIPMPlanetPosVel");
  estkPlanetFieldAcc                            = (DLL_estkPlanetFieldAcc                       *) ::GetProcAddress(estk_bc50_dll,"_estkPlanetFieldAcc");
  estkNorm2Unnorm                               = (DLL_estkNorm2Unnorm                          *) ::GetProcAddress(estk_bc50_dll,"_estkNorm2Unnorm");
  estkUnnorm2Norm                               = (DLL_estkUnnorm2Norm                          *) ::GetProcAddress(estk_bc50_dll,"_estkUnnorm2Norm");
  estkGravModel_R                               = (DLL_estkGravModel_R                          *) ::GetProcAddress(estk_bc50_dll,"_estkGravModel_R");
  estkGravModel_MU                              = (DLL_estkGravModel_MU                         *) ::GetProcAddress(estk_bc50_dll,"_estkGravModel_MU");
  estkGravModel_CR                              = (DLL_estkGravModel_CR                         *) ::GetProcAddress(estk_bc50_dll,"_estkGravModel_CR");
  estk_MU_DE                                    = (DLL_estk_MU_DE                               *) ::GetProcAddress(estk_bc50_dll,"_estk_MU_DE");
  estk_R_DE                                     = (DLL_estk_R_DE                                *) ::GetProcAddress(estk_bc50_dll,"_estk_R_DE");
  estk_EMRAT_DE                                 = (DLL_estk_EMRAT_DE                            *) ::GetProcAddress(estk_bc50_dll,"_estk_EMRAT_DE");
  estk_AU_DE                                    = (DLL_estk_AU_DE                               *) ::GetProcAddress(estk_bc50_dll,"_estk_AU_DE");
  estk_MU_DE_fromtable                          = (DLL_estk_MU_DE_fromtable                     *) ::GetProcAddress(estk_bc50_dll,"_estk_MU_DE_fromtable");
  estk_R_DE_fromtable                           = (DLL_estk_R_DE_fromtable                      *) ::GetProcAddress(estk_bc50_dll,"_estk_R_DE_fromtable");
  estk_Omega                                    = (DLL_estk_Omega                               *) ::GetProcAddress(estk_bc50_dll,"_estk_Omega");
  estkGetMatrixJ2000ToGRH                       = (DLL_estkGetMatrixJ2000ToGRH                  *) ::GetProcAddress(estk_bc50_dll,"_estkGetMatrixJ2000ToGRH");
  estkGetMatrixGRHToJ2000                       = (DLL_estkGetMatrixGRHToJ2000                  *) ::GetProcAddress(estk_bc50_dll,"_estkGetMatrixGRHToJ2000");
  estkExtendMatrixJ2000ToGRH                    = (DLL_estkExtendMatrixJ2000ToGRH               *) ::GetProcAddress(estk_bc50_dll,"_estkExtendMatrixJ2000ToGRH");
  estkExtendMatrixGRHToJ2000                    = (DLL_estkExtendMatrixGRHToJ2000               *) ::GetProcAddress(estk_bc50_dll,"_estkExtendMatrixGRHToJ2000");
  estkJ2000ToGRH                                = (DLL_estkJ2000ToGRH                           *) ::GetProcAddress(estk_bc50_dll,"_estkJ2000ToGRH");
  estkGRHToJ2000                                = (DLL_estkGRHToJ2000                           *) ::GetProcAddress(estk_bc50_dll,"_estkGRHToJ2000");
  estkTEMEToJ2000                               = (DLL_estkTEMEToJ2000                          *) ::GetProcAddress(estk_bc50_dll,"_estkTEMEToJ2000");
  estkJ2000ToTEME                               = (DLL_estkJ2000ToTEME                          *) ::GetProcAddress(estk_bc50_dll,"_estkJ2000ToTEME");
  estkFIXToJ2000                                = (DLL_estkFIXToJ2000                           *) ::GetProcAddress(estk_bc50_dll,"_estkFIXToJ2000");
  estkJ2000ToFIX                                = (DLL_estkJ2000ToFIX                           *) ::GetProcAddress(estk_bc50_dll,"_estkJ2000ToFIX");
  estkRotateJ2000ToGRH                          = (DLL_estkRotateJ2000ToGRH                     *) ::GetProcAddress(estk_bc50_dll,"_estkRotateJ2000ToGRH");
  estkRotateGRHToJ2000                          = (DLL_estkRotateGRHToJ2000                     *) ::GetProcAddress(estk_bc50_dll,"_estkRotateGRHToJ2000");
  estkGetMatrix_N_M                             = (DLL_estkGetMatrix_N_M                        *) ::GetProcAddress(estk_bc50_dll,"_estkGetMatrix_N_M");
  estkGetMatrixTEMEToJ2000                      = (DLL_estkGetMatrixTEMEToJ2000                 *) ::GetProcAddress(estk_bc50_dll,"_estkGetMatrixTEMEToJ2000");
  estkGetMatrixJ2000ToTEME                      = (DLL_estkGetMatrixJ2000ToTEME                 *) ::GetProcAddress(estk_bc50_dll,"_estkGetMatrixJ2000ToTEME");
  estkGetMatrXYZ2RNB                            = (DLL_estkGetMatrXYZ2RNB                       *) ::GetProcAddress(estk_bc50_dll,"_estkGetMatrXYZ2RNB");
  estk_iau_pmat76                               = (DLL_estk_iau_pmat76                          *) ::GetProcAddress(estk_bc50_dll,"_estk_iau_pmat76");
  estk_iau_Ecliptic1980                         = (DLL_estk_iau_Ecliptic1980                    *) ::GetProcAddress(estk_bc50_dll,"_estk_iau_Ecliptic1980");
  estkExtendMatrixJ2000ToTEME                   = (DLL_estkExtendMatrixJ2000ToTEME              *) ::GetProcAddress(estk_bc50_dll,"_estkExtendMatrixJ2000ToTEME");
  estkExtendMatrixTEMEToJ2000                   = (DLL_estkExtendMatrixTEMEToJ2000              *) ::GetProcAddress(estk_bc50_dll,"_estkExtendMatrixTEMEToJ2000");
  estkModDiffSV                                 = (DLL_estkModDiffSV                            *) ::GetProcAddress(estk_bc50_dll,"_estkModDiffSV");
  estkScalSV                                    = (DLL_estkScalSV                               *) ::GetProcAddress(estk_bc50_dll,"_estkScalSV");
  estkModSV                                     = (DLL_estkModSV                                *) ::GetProcAddress(estk_bc50_dll,"_estkModSV");
  estkNegSV                                     = (DLL_estkNegSV                                *) ::GetProcAddress(estk_bc50_dll,"_estkNegSV");
  estkDiffSV                                    = (DLL_estkDiffSV                               *) ::GetProcAddress(estk_bc50_dll,"_estkDiffSV");
  estkAddSV                                     = (DLL_estkAddSV                                *) ::GetProcAddress(estk_bc50_dll,"_estkAddSV");
  estkCoefMultSV                                = (DLL_estkCoefMultSV                           *) ::GetProcAddress(estk_bc50_dll,"_estkCoefMultSV");
  estkVecMd                                     = (DLL_estkVecMd                                *) ::GetProcAddress(estk_bc50_dll,"_estkVecMd");
  estkVecAdd                                    = (DLL_estkVecAdd                               *) ::GetProcAddress(estk_bc50_dll,"_estkVecAdd");
  estkVecDif                                    = (DLL_estkVecDif                               *) ::GetProcAddress(estk_bc50_dll,"_estkVecDif");
  estkScal                                      = (DLL_estkScal                                 *) ::GetProcAddress(estk_bc50_dll,"_estkScal");
  estkMod                                       = (DLL_estkMod                                  *) ::GetProcAddress(estk_bc50_dll,"_estkMod");
  estkNorm                                      = (DLL_estkNorm                                 *) ::GetProcAddress(estk_bc50_dll,"_estkNorm");
  estkVecMul                                    = (DLL_estkVecMul                               *) ::GetProcAddress(estk_bc50_dll,"_estkVecMul");
  estkCosa                                      = (DLL_estkCosa                                 *) ::GetProcAddress(estk_bc50_dll,"_estkCosa");
  estkDmod                                      = (DLL_estkDmod                                 *) ::GetProcAddress(estk_bc50_dll,"_estkDmod");
  estkAnp                                       = (DLL_estkAnp                                  *) ::GetProcAddress(estk_bc50_dll,"_estkAnp");
  estkAnpm                                      = (DLL_estkAnpm                                 *) ::GetProcAddress(estk_bc50_dll,"_estkAnpm");
  estkAcose                                     = (DLL_estkAcose                                *) ::GetProcAddress(estk_bc50_dll,"_estkAcose");
  estkCross                                     = (DLL_estkCross                                *) ::GetProcAddress(estk_bc50_dll,"_estkCross");
  estkUnitv                                     = (DLL_estkUnitv                                *) ::GetProcAddress(estk_bc50_dll,"_estkUnitv");
  estkMatrixMul                                 = (DLL_estkMatrixMul                            *) ::GetProcAddress(estk_bc50_dll,"_estkMatrixMul");
  estkTransp                                    = (DLL_estkTransp                               *) ::GetProcAddress(estk_bc50_dll,"_estkTransp");
  estkTranspAB                                  = (DLL_estkTranspAB                             *) ::GetProcAddress(estk_bc50_dll,"_estkTranspAB");
  estkGauss                                     = (DLL_estkGauss                                *) ::GetProcAddress(estk_bc50_dll,"_estkGauss");
  estkInvMatrixGauss                            = (DLL_estkInvMatrixGauss                       *) ::GetProcAddress(estk_bc50_dll,"_estkInvMatrixGauss");
  estk_MHK_fi                                   = (DLL_estk_MHK_fi                              *) ::GetProcAddress(estk_bc50_dll,"_estk_MHK_fi");
  estk_MHK                                      = (DLL_estk_MHK                                 *) ::GetProcAddress(estk_bc50_dll,"_estk_MHK");
  estk_inv_mat_svdz                             = (DLL_estk_inv_mat_svdz                        *) ::GetProcAddress(estk_bc50_dll,"_estk_inv_mat_svdz");
  estk_pinv_mat_svdz                            = (DLL_estk_pinv_mat_svdz                       *) ::GetProcAddress(estk_bc50_dll,"_estk_pinv_mat_svdz");
  estkYear                                      = (DLL_estkYear                                 *) ::GetProcAddress(estk_bc50_dll,"_estkYear");
  estkMonth                                     = (DLL_estkMonth                                *) ::GetProcAddress(estk_bc50_dll,"_estkMonth");
  estkDay                                       = (DLL_estkDay                                  *) ::GetProcAddress(estk_bc50_dll,"_estkDay");
  estkHour                                      = (DLL_estkHour                                 *) ::GetProcAddress(estk_bc50_dll,"_estkHour");
  estkMin                                       = (DLL_estkMin                                  *) ::GetProcAddress(estk_bc50_dll,"_estkMin");
  estkSec                                       = (DLL_estkSec                                  *) ::GetProcAddress(estk_bc50_dll,"_estkSec");
  estkDSec                                      = (DLL_estkDSec                                 *) ::GetProcAddress(estk_bc50_dll,"_estkDSec");
  estkGregorianDateToJulianDate                 = (DLL_estkGregorianDateToJulianDate            *) ::GetProcAddress(estk_bc50_dll,"_estkGregorianDateToJulianDate");
  estkJulianDateToGregorianDate                 = (DLL_estkJulianDateToGregorianDate            *) ::GetProcAddress(estk_bc50_dll,"_estkJulianDateToGregorianDate");
  estkFullJulianDateToJulianDate                = (DLL_estkFullJulianDateToJulianDate           *) ::GetProcAddress(estk_bc50_dll,"_estkFullJulianDateToJulianDate");
  estkFullJulianDate                            = (DLL_estkFullJulianDate                       *) ::GetProcAddress(estk_bc50_dll,"_estkFullJulianDate");
  estkE2000JulianDate                           = (DLL_estkE2000JulianDate                      *) ::GetProcAddress(estk_bc50_dll,"_estkE2000JulianDate");
  estkE1950JulianDate                           = (DLL_estkE1950JulianDate                      *) ::GetProcAddress(estk_bc50_dll,"_estkE1950JulianDate");
  estkMJDJulianDate                             = (DLL_estkMJDJulianDate                        *) ::GetProcAddress(estk_bc50_dll,"_estkMJDJulianDate");
  estkTAIminusUTC                               = (DLL_estkTAIminusUTC                          *) ::GetProcAddress(estk_bc50_dll,"_estkTAIminusUTC");
  estkDeltaBetweenUTC                           = (DLL_estkDeltaBetweenUTC                      *) ::GetProcAddress(estk_bc50_dll,"_estkDeltaBetweenUTC");
  estkUTCSU2UTC                                 = (DLL_estkUTCSU2UTC                            *) ::GetProcAddress(estk_bc50_dll,"_estkUTCSU2UTC");
  estkUTC2UTCSU                                 = (DLL_estkUTC2UTCSU                            *) ::GetProcAddress(estk_bc50_dll,"_estkUTC2UTCSU");
  estkAddTAISecToUTC                            = (DLL_estkAddTAISecToUTC                       *) ::GetProcAddress(estk_bc50_dll,"_estkAddTAISecToUTC");
  estkLeapGPS                                   = (DLL_estkLeapGPS                              *) ::GetProcAddress(estk_bc50_dll,"_estkLeapGPS");
  estkDate2Jd                                   = (DLL_estkDate2Jd                              *) ::GetProcAddress(estk_bc50_dll,"_estkDate2Jd");
  estkJd2Date                                   = (DLL_estkJd2Date                              *) ::GetProcAddress(estk_bc50_dll,"_estkJd2Date");
  estkLastBigYear                               = (DLL_estkLastBigYear                          *) ::GetProcAddress(estk_bc50_dll,"_estkLastBigYear");
  estkNA                                        = (DLL_estkNA                                   *) ::GetProcAddress(estk_bc50_dll,"_estkNA");
  estkN4                                        = (DLL_estkN4                                   *) ::GetProcAddress(estk_bc50_dll,"_estkN4");
  estkDayOfYear                                 = (DLL_estkDayOfYear                            *) ::GetProcAddress(estk_bc50_dll,"_estkDayOfYear");
  estk_iau_gstime1980                           = (DLL_estk_iau_gstime1980                      *) ::GetProcAddress(estk_bc50_dll,"_estk_iau_gstime1980");
  estkUTC2JulianDate                            = (DLL_estkUTC2JulianDate                       *) ::GetProcAddress(estk_bc50_dll,"_estkUTC2JulianDate");
  estk_iau_getNorthPole                         = (DLL_estk_iau_getNorthPole                    *) ::GetProcAddress(estk_bc50_dll,"_estk_iau_getNorthPole");
  estkGPSZeroDate                               = (DLL_estkGPSZeroDate                          *) ::GetProcAddress(estk_bc50_dll,"_estkGPSZeroDate");
  estkGLNZeroDate                               = (DLL_estkGLNZeroDate                          *) ::GetProcAddress(estk_bc50_dll,"_estkGLNZeroDate");
  estk_atm_ro                                   = (DLL_estk_atm_ro                              *) ::GetProcAddress(estk_bc50_dll,"_estk_atm_ro");
  estk_SunNormVectorWGS84                       = (DLL_estk_SunNormVectorWGS84                  *) ::GetProcAddress(estk_bc50_dll,"_estk_SunNormVectorWGS84");
  estk_atm_Get_F0_SunIndex                      = (DLL_estk_atm_Get_F0_SunIndex                 *) ::GetProcAddress(estk_bc50_dll,"_estk_atm_Get_F0_SunIndex");
  estk_atm_GetFixedSunIndex                     = (DLL_estk_atm_GetFixedSunIndex                *) ::GetProcAddress(estk_bc50_dll,"_estk_atm_GetFixedSunIndex");
  estk_atm_GetTableSunIndex                     = (DLL_estk_atm_GetTableSunIndex                *) ::GetProcAddress(estk_bc50_dll,"_estk_atm_GetTableSunIndex");
  estk_atm_GetAcc                               = (DLL_estk_atm_GetAcc                          *) ::GetProcAddress(estk_bc50_dll,"_estk_atm_GetAcc");
  estk_roa1977                                  = (DLL_estk_roa1977                             *) ::GetProcAddress(estk_bc50_dll,"_estk_roa1977");
  estk_roa1981                                  = (DLL_estk_roa1981                             *) ::GetProcAddress(estk_bc50_dll,"_estk_roa1981");
  estk_roaMSISE                                 = (DLL_estk_roaMSISE                            *) ::GetProcAddress(estk_bc50_dll,"_estk_roaMSISE");
  estk_roMars                                   = (DLL_estk_roMars                              *) ::GetProcAddress(estk_bc50_dll,"_estk_roMars");
  estk_msise_gtd                                = (DLL_estk_msise_gtd                           *) ::GetProcAddress(estk_bc50_dll,"_estk_msise_gtd");
  estkInitForec                                 = (DLL_estkInitForec                            *) ::GetProcAddress(estk_bc50_dll,"_estkInitForec");
  estkExecForec                                 = (DLL_estkExecForec                            *) ::GetProcAddress(estk_bc50_dll,"_estkExecForec");
  estkPredictMatrix                             = (DLL_estkPredictMatrix                        *) ::GetProcAddress(estk_bc50_dll,"_estkPredictMatrix");
  estkuplan                                     = (DLL_estkuplan                                *) ::GetProcAddress(estk_bc50_dll,"_estkuplan");
  estksunpr                                     = (DLL_estksunpr                                *) ::GetProcAddress(estk_bc50_dll,"_estksunpr");
  estkView                                      = (DLL_estkView                                 *) ::GetProcAddress(estk_bc50_dll,"_estkView");
  estkvargr                                     = (DLL_estkvargr                                *) ::GetProcAddress(estk_bc50_dll,"_estkvargr");
  estk_drvatm                                   = (DLL_estk_drvatm                              *) ::GetProcAddress(estk_bc50_dll,"_estk_drvatm");
  estk_drvgrav                                  = (DLL_estk_drvgrav                             *) ::GetProcAddress(estk_bc50_dll,"_estk_drvgrav");
  estk_Get_AccDU                                = (DLL_estk_Get_AccDU                           *) ::GetProcAddress(estk_bc50_dll,"_estk_Get_AccDU");
  estkPlanetON                                  = (DLL_estkPlanetON                             *) ::GetProcAddress(estk_bc50_dll,"_estkPlanetON");
  estkPlanetOFF                                 = (DLL_estkPlanetOFF                            *) ::GetProcAddress(estk_bc50_dll,"_estkPlanetOFF");
  estk_SVToKepler                               = (DLL_estk_SVToKepler                          *) ::GetProcAddress(estk_bc50_dll,"_estk_SVToKepler");
  estk_SVFromKepler                             = (DLL_estk_SVFromKepler                        *) ::GetProcAddress(estk_bc50_dll,"_estk_SVFromKepler");
  estk_SVToKeplerUniversal                      = (DLL_estk_SVToKeplerUniversal                 *) ::GetProcAddress(estk_bc50_dll,"_estk_SVToKeplerUniversal");
  estk_SVFromKeplerUniversal                    = (DLL_estk_SVFromKeplerUniversal               *) ::GetProcAddress(estk_bc50_dll,"_estk_SVFromKeplerUniversal");
  estk_InitKepler                               = (DLL_estk_InitKepler                          *) ::GetProcAddress(estk_bc50_dll,"_estk_InitKepler");
  estk_InitKeplerUniversal                      = (DLL_estk_InitKeplerUniversal                 *) ::GetProcAddress(estk_bc50_dll,"_estk_InitKeplerUniversal");
  estk_InitHyperbolaKeplerUniversalOut          = (DLL_estk_InitHyperbolaKeplerUniversalOut     *) ::GetProcAddress(estk_bc50_dll,"_estk_InitHyperbolaKeplerUniversalOut");
  estk_InitHyperbolaKeplerOut                   = (DLL_estk_InitHyperbolaKeplerOut              *) ::GetProcAddress(estk_bc50_dll,"_estk_InitHyperbolaKeplerOut");
  estk_InitHyperbolaKeplerUniversalIn           = (DLL_estk_InitHyperbolaKeplerUniversalIn      *) ::GetProcAddress(estk_bc50_dll,"_estk_InitHyperbolaKeplerUniversalIn");
  estk_calc_dksi_eta_t                          = (DLL_estk_calc_dksi_eta_t                     *) ::GetProcAddress(estk_bc50_dll,"_estk_calc_dksi_eta_t");
  estkLongitude                                 = (DLL_estkLongitude                            *) ::GetProcAddress(estk_bc50_dll,"_estkLongitude");
  estkLatitude                                  = (DLL_estkLatitude                             *) ::GetProcAddress(estk_bc50_dll,"_estkLatitude");
  estkHeight                                    = (DLL_estkHeight                               *) ::GetProcAddress(estk_bc50_dll,"_estkHeight");
  estkFLH2XYZ                                   = (DLL_estkFLH2XYZ                              *) ::GetProcAddress(estk_bc50_dll,"_estkFLH2XYZ");
  estkXYZ2FLH                                   = (DLL_estkXYZ2FLH                              *) ::GetProcAddress(estk_bc50_dll,"_estkXYZ2FLH");
  estkRightf                                    = (DLL_estkRightf                               *) ::GetProcAddress(estk_bc50_dll,"_estkRightf");
  estkRk8c                                      = (DLL_estkRk8c                                 *) ::GetProcAddress(estk_bc50_dll,"_estkRk8c");
  estkRuku4                                     = (DLL_estkRuku4                                *) ::GetProcAddress(estk_bc50_dll,"_estkRuku4");
  estkRuku4step                                 = (DLL_estkRuku4step                            *) ::GetProcAddress(estk_bc50_dll,"_estkRuku4step");
  estkShampineGordon                            = (DLL_estkShampineGordon                       *) ::GetProcAddress(estk_bc50_dll,"_estkShampineGordon");
  estkShampineGordonStep                        = (DLL_estkShampineGordonStep                   *) ::GetProcAddress(estk_bc50_dll,"_estkShampineGordonStep");
  estkShampineGordonIntrp                       = (DLL_estkShampineGordonIntrp                  *) ::GetProcAddress(estk_bc50_dll,"_estkShampineGordonIntrp");
  estkDop853_InitStep                           = (DLL_estkDop853_InitStep                      *) ::GetProcAddress(estk_bc50_dll,"_estkDop853_InitStep");
  estkDop853                                    = (DLL_estkDop853                               *) ::GetProcAddress(estk_bc50_dll,"_estkDop853");
  estkIPMDEWriteForONBOARD                      = (DLL_estkIPMDEWriteForONBOARD                 *) ::GetProcAddress(estk_bc50_dll,"_estkIPMDEWriteForONBOARD");
  estk_glnReadAlmanacFromFile                   = (DLL_estk_glnReadAlmanacFromFile              *) ::GetProcAddress(estk_bc50_dll,"_estk_glnReadAlmanacFromFile");
  estk_glnWriteAlmanacToFile                    = (DLL_estk_glnWriteAlmanacToFile               *) ::GetProcAddress(estk_bc50_dll,"_estk_glnWriteAlmanacToFile");
  estk_glnInitAlmanacFromFile                   = (DLL_estk_glnInitAlmanacFromFile              *) ::GetProcAddress(estk_bc50_dll,"_estk_glnInitAlmanacFromFile");
  estk_glnOutAlmanacToFile                      = (DLL_estk_glnOutAlmanacToFile                 *) ::GetProcAddress(estk_bc50_dll,"_estk_glnOutAlmanacToFile");
  estk_glnSVFromAlmanac                         = (DLL_estk_glnSVFromAlmanac                    *) ::GetProcAddress(estk_bc50_dll,"_estk_glnSVFromAlmanac");
  estk_gln2UniversalAlmanac                     = (DLL_estk_gln2UniversalAlmanac                *) ::GetProcAddress(estk_bc50_dll,"_estk_gln2UniversalAlmanac");
  estk_glnSVFromEphemeris                       = (DLL_estk_glnSVFromEphemeris                  *) ::GetProcAddress(estk_bc50_dll,"_estk_glnSVFromEphemeris");
  estkGLNrightf                                 = (DLL_estkGLNrightf                            *) ::GetProcAddress(estk_bc50_dll,"_estkGLNrightf");
  estk_glnCreateAlmanacFromSV                   = (DLL_estk_glnCreateAlmanacFromSV              *) ::GetProcAddress(estk_bc50_dll,"_estk_glnCreateAlmanacFromSV");
  estk_UniversalAlmanac2gln                     = (DLL_estk_UniversalAlmanac2gln                *) ::GetProcAddress(estk_bc50_dll,"_estk_UniversalAlmanac2gln");
  estk_glnRoundingAlmanac                       = (DLL_estk_glnRoundingAlmanac                  *) ::GetProcAddress(estk_bc50_dll,"_estk_glnRoundingAlmanac");
  estk_glnRoundingEphemeris                     = (DLL_estk_glnRoundingEphemeris                *) ::GetProcAddress(estk_bc50_dll,"_estk_glnRoundingEphemeris");
  estk_glnRoundingClock                         = (DLL_estk_glnRoundingClock                    *) ::GetProcAddress(estk_bc50_dll,"_estk_glnRoundingClock");
  estk_glnCreateAlmanac                         = (DLL_estk_glnCreateAlmanac                    *) ::GetProcAddress(estk_bc50_dll,"_estk_glnCreateAlmanac");
  estk_glnInitAlmanac                           = (DLL_estk_glnInitAlmanac                      *) ::GetProcAddress(estk_bc50_dll,"_estk_glnInitAlmanac");
  estk_Almanac_gln2gps                          = (DLL_estk_Almanac_gln2gps                     *) ::GetProcAddress(estk_bc50_dll,"_estk_Almanac_gln2gps");
  estk_Almanac_gps2gln                          = (DLL_estk_Almanac_gps2gln                     *) ::GetProcAddress(estk_bc50_dll,"_estk_Almanac_gps2gln");
  estk_glnAddPeriodToAlmanac                    = (DLL_estk_glnAddPeriodToAlmanac               *) ::GetProcAddress(estk_bc50_dll,"_estk_glnAddPeriodToAlmanac");
  estk_glnEpochAlmanac                          = (DLL_estk_glnEpochAlmanac                     *) ::GetProcAddress(estk_bc50_dll,"_estk_glnEpochAlmanac");
  estk_glnGetEphemerisEpoch                     = (DLL_estk_glnGetEphemerisEpoch                *) ::GetProcAddress(estk_bc50_dll,"_estk_glnGetEphemerisEpoch");
  estk_gpsReadAlmanacFromFile                   = (DLL_estk_gpsReadAlmanacFromFile              *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsReadAlmanacFromFile");
  estk_gpsWriteAlmanacToFile                    = (DLL_estk_gpsWriteAlmanacToFile               *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsWriteAlmanacToFile");
  estk_gpsInitAlmanacFromFile                   = (DLL_estk_gpsInitAlmanacFromFile              *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsInitAlmanacFromFile");
  estk_gpsOutAlmanacToFile                      = (DLL_estk_gpsOutAlmanacToFile                 *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsOutAlmanacToFile");
  estk_gpsSVFromAlmanac                         = (DLL_estk_gpsSVFromAlmanac                    *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsSVFromAlmanac");
  estk_gps2UniversalAlmanac                     = (DLL_estk_gps2UniversalAlmanac                *) ::GetProcAddress(estk_bc50_dll,"_estk_gps2UniversalAlmanac");
  estk_gpsSVFromEphemeris                       = (DLL_estk_gpsSVFromEphemeris                  *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsSVFromEphemeris");
  estk_gpsAlmanacToa                            = (DLL_estk_gpsAlmanacToa                       *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsAlmanacToa");
  estk_gpsCreateAlmanacFromSV                   = (DLL_estk_gpsCreateAlmanacFromSV              *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsCreateAlmanacFromSV");
  estk_UniversalAlmanac2gps                     = (DLL_estk_UniversalAlmanac2gps                *) ::GetProcAddress(estk_bc50_dll,"_estk_UniversalAlmanac2gps");
  estk_gpsRoundingAlmanac                       = (DLL_estk_gpsRoundingAlmanac                  *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsRoundingAlmanac");
  estk_gpsRoundingEphemeris                     = (DLL_estk_gpsRoundingEphemeris                *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsRoundingEphemeris");
  estk_gpsRoundingClock                         = (DLL_estk_gpsRoundingClock                    *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsRoundingClock");
  estk_gpsCreateAlmanac                         = (DLL_estk_gpsCreateAlmanac                    *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsCreateAlmanac");
  estk_gpsInitAlmanac                           = (DLL_estk_gpsInitAlmanac                      *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsInitAlmanac");
  estk_gpsEpochAlmanac                          = (DLL_estk_gpsEpochAlmanac                     *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsEpochAlmanac");
  estk_gpsGetEphemerisEpoch                     = (DLL_estk_gpsGetEphemerisEpoch                *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsGetEphemerisEpoch");
  estk_glnInitUniversalAlmanacFromFile          = (DLL_estk_glnInitUniversalAlmanacFromFile     *) ::GetProcAddress(estk_bc50_dll,"_estk_glnInitUniversalAlmanacFromFile");
  estk_gpsInitUniversalAlmanacFromFile          = (DLL_estk_gpsInitUniversalAlmanacFromFile     *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsInitUniversalAlmanacFromFile");
  estk_glnImproveEphemeris                      = (DLL_estk_glnImproveEphemeris                 *) ::GetProcAddress(estk_bc50_dll,"_estk_glnImproveEphemeris");
  estk_gpsImproveEphemeris                      = (DLL_estk_gpsImproveEphemeris                 *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsImproveEphemeris");
  estk_SVFromUniversalAlmanac                   = (DLL_estk_SVFromUniversalAlmanac              *) ::GetProcAddress(estk_bc50_dll,"_estk_SVFromUniversalAlmanac");
  estkCreateUniversalAlmanacFromSV              = (DLL_estkCreateUniversalAlmanacFromSV         *) ::GetProcAddress(estk_bc50_dll,"_estkCreateUniversalAlmanacFromSV");
  estk_GLN_ImproveAlmanac                       = (DLL_estk_GLN_ImproveAlmanac                  *) ::GetProcAddress(estk_bc50_dll,"_estk_GLN_ImproveAlmanac");
  estk_GPS_ImproveAlmanac                       = (DLL_estk_GPS_ImproveAlmanac                  *) ::GetProcAddress(estk_bc50_dll,"_estk_GPS_ImproveAlmanac");
  estkGLNClock2CompactGLNClock                  = (DLL_estkGLNClock2CompactGLNClock             *) ::GetProcAddress(estk_bc50_dll,"_estkGLNClock2CompactGLNClock");
  estkGPSClock2CompactGPSClock                  = (DLL_estkGPSClock2CompactGPSClock             *) ::GetProcAddress(estk_bc50_dll,"_estkGPSClock2CompactGPSClock");
  estkGPSION2CompactGPSION                      = (DLL_estkGPSION2CompactGPSION                 *) ::GetProcAddress(estk_bc50_dll,"_estkGPSION2CompactGPSION");
  estk_rnx_read_obs                             = (DLL_estk_rnx_read_obs                        *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_read_obs");
  estk_rnx_read_head_obs                        = (DLL_estk_rnx_read_head_obs                   *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_read_head_obs");
  estk_rnx_write_obs                            = (DLL_estk_rnx_write_obs                       *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_write_obs");
  estk_rnx_write_head_obs                       = (DLL_estk_rnx_write_head_obs                  *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_write_head_obs");
  estk_rnx_write_meas                           = (DLL_estk_rnx_write_meas                      *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_write_meas");
  estk_rnx_read_meas                            = (DLL_estk_rnx_read_meas                       *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_read_meas");
  estk_rnx_read_gln                             = (DLL_estk_rnx_read_gln                        *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_read_gln");
  estk_rnx_write_gln                            = (DLL_estk_rnx_write_gln                       *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_write_gln");
  estk_rnx_write_head_gln                       = (DLL_estk_rnx_write_head_gln                  *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_write_head_gln");
  estk_rnx_write_Ephemeris_gln                  = (DLL_estk_rnx_write_Ephemeris_gln             *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_write_Ephemeris_gln");
  estk_rnx_read_gps                             = (DLL_estk_rnx_read_gps                        *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_read_gps");
  estk_rnx_write_gps                            = (DLL_estk_rnx_write_gps                       *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_write_gps");
  estk_rnx_write_head_gps                       = (DLL_estk_rnx_write_head_gps                  *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_write_head_gps");
  estk_rnx_write_Ephemeris_gps                  = (DLL_estk_rnx_write_Ephemeris_gps             *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_write_Ephemeris_gps");
  estk_rnx_destroy_gps                          = (DLL_estk_rnx_destroy_gps                     *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_destroy_gps");
  estk_rnx_destroy_gln                          = (DLL_estk_rnx_destroy_gln                     *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_destroy_gln");
  estk_rnx_destroy_obs                          = (DLL_estk_rnx_destroy_obs                     *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_destroy_obs");
  estk_rnxtoFORTRANFormat                       = (DLL_estk_rnxtoFORTRANFormat                  *) ::GetProcAddress(estk_bc50_dll,"_estk_rnxtoFORTRANFormat");
  estk_tle_Read                                 = (DLL_estk_tle_Read                            *) ::GetProcAddress(estk_bc50_dll,"_estk_tle_Read");
  estk_tle_Write                                = (DLL_estk_tle_Write                           *) ::GetProcAddress(estk_bc50_dll,"_estk_tle_Write");
  estk_tle_ExecSGP4_TEME                        = (DLL_estk_tle_ExecSGP4_TEME                   *) ::GetProcAddress(estk_bc50_dll,"_estk_tle_ExecSGP4_TEME");
  estk_tle_ExecSGP4_J2000                       = (DLL_estk_tle_ExecSGP4_J2000                  *) ::GetProcAddress(estk_bc50_dll,"_estk_tle_ExecSGP4_J2000");
  estk_tle_ExecSGP4_SV                          = (DLL_estk_tle_ExecSGP4_SV                     *) ::GetProcAddress(estk_bc50_dll,"_estk_tle_ExecSGP4_SV");
  estk_tle_CreateFromSV                         = (DLL_estk_tle_CreateFromSV                    *) ::GetProcAddress(estk_bc50_dll,"_estk_tle_CreateFromSV");
  estkDbl2Int0                                  = (DLL_estkDbl2Int0                             *) ::GetProcAddress(estk_bc50_dll,"_estkDbl2Int0");
  estkWarning                                   = (DLL_estkWarning                              *) ::GetProcAddress(estk_bc50_dll,"_estkWarning");
  estkDPrint                                    = (DLL_estkDPrint                               *) ::GetProcAddress(estk_bc50_dll,"_estkDPrint");
  estkDAYPrint                                  = (DLL_estkDAYPrint                             *) ::GetProcAddress(estk_bc50_dll,"_estkDAYPrint");
  estkTIMEPrint                                 = (DLL_estkTIMEPrint                            *) ::GetProcAddress(estk_bc50_dll,"_estkTIMEPrint");
  estkAnglePrint                                = (DLL_estkAnglePrint                           *) ::GetProcAddress(estk_bc50_dll,"_estkAnglePrint");
  estkDegreePrint                               = (DLL_estkDegreePrint                          *) ::GetProcAddress(estk_bc50_dll,"_estkDegreePrint");
  estk_PrintKepler                              = (DLL_estk_PrintKepler                         *) ::GetProcAddress(estk_bc50_dll,"_estk_PrintKepler");
  estkVersion                                   = (DLL_estkVersion                              *) ::GetProcAddress(estk_bc50_dll,"_estkVersion");
  estkWinToDos                                  = (DLL_estkWinToDos                             *) ::GetProcAddress(estk_bc50_dll,"_estkWinToDos");
  estk_filesize                                 = (DLL_estk_filesize                            *) ::GetProcAddress(estk_bc50_dll,"_estk_filesize");
  estk_GPSEphemeris2gpsRinexEphemeris           = (DLL_estk_GPSEphemeris2gpsRinexEphemeris      *) ::GetProcAddress(estk_bc50_dll,"_estk_GPSEphemeris2gpsRinexEphemeris");
  estk_gpsRinexEphemeris2GPSEphemeris           = (DLL_estk_gpsRinexEphemeris2GPSEphemeris      *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsRinexEphemeris2GPSEphemeris");
  estk_GLNEphemeris2glnRinexEphemeris           = (DLL_estk_GLNEphemeris2glnRinexEphemeris      *) ::GetProcAddress(estk_bc50_dll,"_estk_GLNEphemeris2glnRinexEphemeris");
  estk_glnRinexEphemeris2GLNEphemeris           = (DLL_estk_glnRinexEphemeris2GLNEphemeris      *) ::GetProcAddress(estk_bc50_dll,"_estk_glnRinexEphemeris2GLNEphemeris");
  estk_GPSEphemeris2CompactEphemeris            = (DLL_estk_GPSEphemeris2CompactEphemeris       *) ::GetProcAddress(estk_bc50_dll,"_estk_GPSEphemeris2CompactEphemeris");
  estk_gpsRinexEphemeris2CompactEphemeris       = (DLL_estk_gpsRinexEphemeris2CompactEphemeris  *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsRinexEphemeris2CompactEphemeris");
  estk_CompactEphemeris2GPSEphemeris            = (DLL_estk_CompactEphemeris2GPSEphemeris       *) ::GetProcAddress(estk_bc50_dll,"_estk_CompactEphemeris2GPSEphemeris");
  estk_gpsCompactEphemeris2RinexEphemeris       = (DLL_estk_gpsCompactEphemeris2RinexEphemeris  *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsCompactEphemeris2RinexEphemeris");
  estk_GLNEphemeris2CompactEphemeris            = (DLL_estk_GLNEphemeris2CompactEphemeris       *) ::GetProcAddress(estk_bc50_dll,"_estk_GLNEphemeris2CompactEphemeris");
  estk_glnRinexEphemeris2CompactEphemeris       = (DLL_estk_glnRinexEphemeris2CompactEphemeris  *) ::GetProcAddress(estk_bc50_dll,"_estk_glnRinexEphemeris2CompactEphemeris");
  estk_CompactEphemeris2GLNEphemeris            = (DLL_estk_CompactEphemeris2GLNEphemeris       *) ::GetProcAddress(estk_bc50_dll,"_estk_CompactEphemeris2GLNEphemeris");
  estk_glnCompactEphemeris2RinexEphemeris       = (DLL_estk_glnCompactEphemeris2RinexEphemeris  *) ::GetProcAddress(estk_bc50_dll,"_estk_glnCompactEphemeris2RinexEphemeris");
  estk_rnx_read_Ephemeris_gps                   = (DLL_estk_rnx_read_Ephemeris_gps              *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_read_Ephemeris_gps");
  estk_rnx_read_Ephemeris_gln                   = (DLL_estk_rnx_read_Ephemeris_gln              *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_read_Ephemeris_gln");
  estk_gpsEpochCompactEphemeris                 = (DLL_estk_gpsEpochCompactEphemeris            *) ::GetProcAddress(estk_bc50_dll,"_estk_gpsEpochCompactEphemeris");
  estk_glnEpochCompactEphemeris                 = (DLL_estk_glnEpochCompactEphemeris            *) ::GetProcAddress(estk_bc50_dll,"_estk_glnEpochCompactEphemeris");
  estk_GLNAlmanac2CompactAlmanac                = (DLL_estk_GLNAlmanac2CompactAlmanac           *) ::GetProcAddress(estk_bc50_dll,"_estk_GLNAlmanac2CompactAlmanac");
  estk_CompactAlmanac2GLNAlmanac                = (DLL_estk_CompactAlmanac2GLNAlmanac           *) ::GetProcAddress(estk_bc50_dll,"_estk_CompactAlmanac2GLNAlmanac");
  estk_GPSAlmanac2CompactAlmanac                = (DLL_estk_GPSAlmanac2CompactAlmanac           *) ::GetProcAddress(estk_bc50_dll,"_estk_GPSAlmanac2CompactAlmanac");
  estk_CompactAlmanac2GPSAlmanac                = (DLL_estk_CompactAlmanac2GPSAlmanac           *) ::GetProcAddress(estk_bc50_dll,"_estk_CompactAlmanac2GPSAlmanac");
  estk_msise_mod                                = (DLL_estk_msise_mod                           *) ::GetProcAddress(estk_bc50_dll,"_estk_msise_mod");
  estk_msise_lg10                               = (DLL_estk_msise_lg10                          *) ::GetProcAddress(estk_bc50_dll,"_estk_msise_lg10");
  estk_gpscode_Page                             = (DLL_estk_gpscode_Page                        *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_Page");
  estk_gpscode_Parity                           = (DLL_estk_gpscode_Parity                      *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_Parity");
  estk_gpscode_Parity300                        = (DLL_estk_gpscode_Parity300                   *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_Parity300");
  estk_gpscode_Page1                            = (DLL_estk_gpscode_Page1                       *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_Page1");
  estk_gpscode_Page2                            = (DLL_estk_gpscode_Page2                       *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_Page2");
  estk_gpscode_Page3                            = (DLL_estk_gpscode_Page3                       *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_Page3");
  estk_gpscode_Page4                            = (DLL_estk_gpscode_Page4                       *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_Page4");
  estk_gpscode_Page5                            = (DLL_estk_gpscode_Page5                       *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_Page5");
  estk_gpscode_PutBit                           = (DLL_estk_gpscode_PutBit                      *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_PutBit");
  estk_gpscode_GetBit                           = (DLL_estk_gpscode_GetBit                      *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_GetBit");
  estk_glncode_CadrString                       = (DLL_estk_glncode_CadrString                  *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_CadrString");
  estk_glncode_String1                          = (DLL_estk_glncode_String1                     *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_String1");
  estk_glncode_String2                          = (DLL_estk_glncode_String2                     *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_String2");
  estk_glncode_String3                          = (DLL_estk_glncode_String3                     *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_String3");
  estk_glncode_String4                          = (DLL_estk_glncode_String4                     *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_String4");
  estk_glncode_String5                          = (DLL_estk_glncode_String5                     *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_String5");
  estk_glncode_String6                          = (DLL_estk_glncode_String6                     *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_String6");
  estk_glncode_String7                          = (DLL_estk_glncode_String7                     *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_String7");
  estk_glncode_String6_1                        = (DLL_estk_glncode_String6_1                   *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_String6_1");
  estk_glncode_String7_1                        = (DLL_estk_glncode_String7_1                   *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_String7_1");
  estk_glncode_Check_Sums                       = (DLL_estk_glncode_Check_Sums                  *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_Check_Sums");
  estk_glncode_ParityWord16                     = (DLL_estk_glncode_ParityWord16                *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_ParityWord16");
  estk_glncode_PutBit                           = (DLL_estk_glncode_PutBit                      *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_PutBit");
  estk_glncode_GetBit                           = (DLL_estk_glncode_GetBit                      *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_GetBit");
  estk_glncode_Codebit20                        = (DLL_estk_glncode_Codebit20                   *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_Codebit20");
  estk_glncode_CreateSuperCadr                  = (DLL_estk_glncode_CreateSuperCadr             *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_CreateSuperCadr");
  estk_gpscode_CreateSuperCadr                  = (DLL_estk_gpscode_CreateSuperCadr             *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_CreateSuperCadr");
  estk_gpscode_PutGPSAlmanac2Subframe           = (DLL_estk_gpscode_PutGPSAlmanac2Subframe      *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_PutGPSAlmanac2Subframe");
  estk_TestViewHKAFromEarth                     = (DLL_estk_TestViewHKAFromEarth                *) ::GetProcAddress(estk_bc50_dll,"_estk_TestViewHKAFromEarth");
  estk_TestViewHKADiagramm                      = (DLL_estk_TestViewHKADiagramm                 *) ::GetProcAddress(estk_bc50_dll,"_estk_TestViewHKADiagramm");
  estk_LightEquation                            = (DLL_estk_LightEquation                       *) ::GetProcAddress(estk_bc50_dll,"_estk_LightEquation");
  estk_getMatrCKIP2WGS84                        = (DLL_estk_getMatrCKIP2WGS84                   *) ::GetProcAddress(estk_bc50_dll,"_estk_getMatrCKIP2WGS84");
  estk_LightEquation_KA_IP                      = (DLL_estk_LightEquation_KA_IP                 *) ::GetProcAddress(estk_bc50_dll,"_estk_LightEquation_KA_IP");
  estk_LightEquation_IP_KA                      = (DLL_estk_LightEquation_IP_KA                 *) ::GetProcAddress(estk_bc50_dll,"_estk_LightEquation_IP_KA");
  estkSubstr                                    = (DLL_estkSubstr                               *) ::GetProcAddress(estk_bc50_dll,"_estkSubstr");
  estk_KAMA_ReadFromFile                        = (DLL_estk_KAMA_ReadFromFile                   *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMA_ReadFromFile");
  estk_KAMA_WriteToFile                         = (DLL_estk_KAMA_WriteToFile                    *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMA_WriteToFile");
  estk_KAMA2INTR                                = (DLL_estk_KAMA2INTR                           *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMA2INTR");
  estk_INTR2KAMA                                = (DLL_estk_INTR2KAMA                           *) ::GetProcAddress(estk_bc50_dll,"_estk_INTR2KAMA");
  estk_KAMAINTR_Write                           = (DLL_estk_KAMAINTR_Write                      *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMAINTR_Write");
  estk_KAMAINTR_Read                            = (DLL_estk_KAMAINTR_Read                       *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMAINTR_Read");
  estk_KAMAINTR_Monot                           = (DLL_estk_KAMAINTR_Monot                      *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMAINTR_Monot");
  estk_KAMAINTR_Statistic                       = (DLL_estk_KAMAINTR_Statistic                  *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMAINTR_Statistic");
  estk_KAMA_StatMas                             = (DLL_estk_KAMA_StatMas                        *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMA_StatMas");
  estk_KAMA_PrintKIAM                           = (DLL_estk_KAMA_PrintKIAM                      *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMA_PrintKIAM");
  estk_KAMAINTR_PrintNev                        = (DLL_estk_KAMAINTR_PrintNev                   *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMAINTR_PrintNev");
  estk_KAMAINTR_Nev                             = (DLL_estk_KAMAINTR_Nev                        *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMAINTR_Nev");
  estk_KAMAINTR_BreakGST                        = (DLL_estk_KAMAINTR_BreakGST                   *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMAINTR_BreakGST");
  estk_KAMA_Func_V                              = (DLL_estk_KAMA_Func_V                         *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMA_Func_V");
  estk_KAMA_Func_R                              = (DLL_estk_KAMA_Func_R                         *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMA_Func_R");
  estk_KAMA_Improve                             = (DLL_estk_KAMA_Improve                        *) ::GetProcAddress(estk_bc50_dll,"_estk_KAMA_Improve");
  estk_FORM_Write                               = (DLL_estk_FORM_Write                          *) ::GetProcAddress(estk_bc50_dll,"_estk_FORM_Write");
  estk_FORM_Read                                = (DLL_estk_FORM_Read                           *) ::GetProcAddress(estk_bc50_dll,"_estk_FORM_Read");
  estk_FORM_Monot                               = (DLL_estk_FORM_Monot                          *) ::GetProcAddress(estk_bc50_dll,"_estk_FORM_Monot");
  estk_FORM100_ReadFromFile                     = (DLL_estk_FORM100_ReadFromFile                *) ::GetProcAddress(estk_bc50_dll,"_estk_FORM100_ReadFromFile");
  estk_FORM43_ReadFromFile                      = (DLL_estk_FORM43_ReadFromFile                 *) ::GetProcAddress(estk_bc50_dll,"_estk_FORM43_ReadFromFile");
  estk_gpscode_CreateCadr                       = (DLL_estk_gpscode_CreateCadr                  *) ::GetProcAddress(estk_bc50_dll,"_estk_gpscode_CreateCadr");
  estk_glncode_CreateCadr                       = (DLL_estk_glncode_CreateCadr                  *) ::GetProcAddress(estk_bc50_dll,"_estk_glncode_CreateCadr");
  estkTideMoonSun                               = (DLL_estkTideMoonSun                          *) ::GetProcAddress(estk_bc50_dll,"_estkTideMoonSun");
  estk_varsp                                    = (DLL_estk_varsp                               *) ::GetProcAddress(estk_bc50_dll,"_estk_varsp");
  estk_AZ_GAMMA_R_V_A                           = (DLL_estk_AZ_GAMMA_R_V_A                      *) ::GetProcAddress(estk_bc50_dll,"_estk_AZ_GAMMA_R_V_A");
  estk_rnx_read_head_gps                        = (DLL_estk_rnx_read_head_gps                   *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_read_head_gps");
  estk_rnx_read_head_gln                        = (DLL_estk_rnx_read_head_gln                   *) ::GetProcAddress(estk_bc50_dll,"_estk_rnx_read_head_gln");
  estkOpenFile                                  = (DLL_estkOpenFile                             *) ::GetProcAddress(estk_bc50_dll,"_estkOpenFile");
  estkCloseFile                                 = (DLL_estkCloseFile                            *) ::GetProcAddress(estk_bc50_dll,"_estkCloseFile");
  estk_UT1minusUTC_OFF                          = (DLL_estk_UT1minusUTC_OFF                     *) ::GetProcAddress(estk_bc50_dll,"_estk_UT1minusUTC_OFF");
  estk_Polus_OFF                                = (DLL_estk_Polus_OFF                           *) ::GetProcAddress(estk_bc50_dll,"_estk_Polus_OFF");
  estk_TAIminusUTC_OFF                          = (DLL_estk_TAIminusUTC_OFF                     *) ::GetProcAddress(estk_bc50_dll,"_estk_TAIminusUTC_OFF");
  estk_UT1minusUTC_ON                           = (DLL_estk_UT1minusUTC_ON                      *) ::GetProcAddress(estk_bc50_dll,"_estk_UT1minusUTC_ON");
  estk_Polus_ON                                 = (DLL_estk_Polus_ON                            *) ::GetProcAddress(estk_bc50_dll,"_estk_Polus_ON");
  estk_TAIminusUTC_ON                           = (DLL_estk_TAIminusUTC_ON                      *) ::GetProcAddress(estk_bc50_dll,"_estk_TAIminusUTC_ON");
  estk_GravDim                                  = (DLL_estk_GravDim                             *) ::GetProcAddress(estk_bc50_dll,"_estk_GravDim");
  estkUTC2Quarter                               = (DLL_estkUTC2Quarter                          *) ::GetProcAddress(estk_bc50_dll,"_estkUTC2Quarter");
  estk_glnB1B2KP                                = (DLL_estk_glnB1B2KP                           *) ::GetProcAddress(estk_bc50_dll,"_estk_glnB1B2KP");
  estkNextLeapGPS                               = (DLL_estkNextLeapGPS                          *) ::GetProcAddress(estk_bc50_dll,"_estkNextLeapGPS");
  estkSetTAISecToQuarter                        = (DLL_estkSetTAISecToQuarter                   *) ::GetProcAddress(estk_bc50_dll,"_estkSetTAISecToQuarter");
  estkDeltaBetweenGLN                           = (DLL_estkDeltaBetweenGLN                      *) ::GetProcAddress(estk_bc50_dll,"_estkDeltaBetweenGLN");
  estkAddTAISecToGLN                            = (DLL_estkAddTAISecToGLN                       *) ::GetProcAddress(estk_bc50_dll,"_estkAddTAISecToGLN");
  estkUTC2GLN                                   = (DLL_estkUTC2GLN                              *) ::GetProcAddress(estk_bc50_dll,"_estkUTC2GLN");
  estkGLN2UTC                                   = (DLL_estkGLN2UTC                              *) ::GetProcAddress(estk_bc50_dll,"_estkGLN2UTC");
  //estkDeltaBetweenGPS                           = (DLL_estkDeltaBetweenGPS                      *) ::GetProcAddress(estk_bc50_dll,"_estkDeltaBetweenGPS");
  //estkAddTAISecToGPS                            = (DLL_estkAddTAISecToGPS                       *) ::GetProcAddress(estk_bc50_dll,"_estkAddTAISecToGPS");
  estkUTC2GPS                                   = (DLL_estkUTC2GPS                              *) ::GetProcAddress(estk_bc50_dll,"_estkUTC2GPS");
  estkGPS2UTC                                   = (DLL_estkGPS2UTC                              *) ::GetProcAddress(estk_bc50_dll,"_estkGPS2UTC");
  estkLastDate_TableTaiUtc                      = (DLL_estkLastDate_TableTaiUtc                 *) ::GetProcAddress(estk_bc50_dll,"_estkLastDate_TableTaiUtc");

  if(estkInitTable                                 == NULL){  fprintf(stderr,"Имя estkInitTable                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkTestInitTable                             == NULL){  fprintf(stderr,"Имя estkTestInitTable                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkInitTableTaiUtc                           == NULL){  fprintf(stderr,"Имя estkInitTableTaiUtc                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkInitTableFinals                           == NULL){  fprintf(stderr,"Имя estkInitTableFinals                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkInitGravField                             == NULL){  fprintf(stderr,"Имя estkInitGravField                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkInitJPLDE                                 == NULL){  fprintf(stderr,"Имя estkInitJPLDE                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkInitIPMDE                                 == NULL){  fprintf(stderr,"Имя estkInitIPMDE                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkInitSOLAR                                 == NULL){  fprintf(stderr,"Имя estkInitSOLAR                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkClearTable                                == NULL){  fprintf(stderr,"Имя estkClearTable                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkClearTaiUtc                               == NULL){  fprintf(stderr,"Имя estkClearTaiUtc                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkClearFinals                               == NULL){  fprintf(stderr,"Имя estkClearFinals                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkClearGravField                            == NULL){  fprintf(stderr,"Имя estkClearGravField                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkFieldWriteForONBOARD                      == NULL){  fprintf(stderr,"Имя estkFieldWriteForONBOARD                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkClearJPLDE                                == NULL){  fprintf(stderr,"Имя estkClearJPLDE                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkClearSOLAR                                == NULL){  fprintf(stderr,"Имя estkClearSOLAR                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkClearIPMDE                                == NULL){  fprintf(stderr,"Имя estkClearIPMDE                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_ipmReadNU                                == NULL){  fprintf(stderr,"Имя estk_ipmReadNU                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_ipmWriteNU                               == NULL){  fprintf(stderr,"Имя estk_ipmWriteNU                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_ipmReadNU_Universal                      == NULL){  fprintf(stderr,"Имя estk_ipmReadNU_Universal                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_ipmWriteNU_Universal                     == NULL){  fprintf(stderr,"Имя estk_ipmWriteNU_Universal                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_NURead_Universal                         == NULL){  fprintf(stderr,"Имя estk_NURead_Universal                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_NUWrite_Universal                        == NULL){  fprintf(stderr,"Имя estk_NUWrite_Universal                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_NURead                                   == NULL){  fprintf(stderr,"Имя estk_NURead                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_NUWrite                                  == NULL){  fprintf(stderr,"Имя estk_NUWrite                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkTchebPosVel                               == NULL){  fprintf(stderr,"Имя estkTchebPosVel                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkJPLDE2IPMDE                               == NULL){  fprintf(stderr,"Имя estkJPLDE2IPMDE                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkIPMDEWriteForONBOARD                      == NULL){  fprintf(stderr,"Имя estkIPMDEWriteForONBOARD                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkIPMDEWrite                                == NULL){  fprintf(stderr,"Имя estkIPMDEWrite                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkPlanetGEO                                 == NULL){  fprintf(stderr,"Имя estkPlanetGEO                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkAllPlanetGEO                              == NULL){  fprintf(stderr,"Имя estkAllPlanetGEO                              не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkExecPlanet                                == NULL){  fprintf(stderr,"Имя estkExecPlanet                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkExecPlanetSystem                          == NULL){  fprintf(stderr,"Имя estkExecPlanetSystem                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkAstroPlanetPosVel                         == NULL){  fprintf(stderr,"Имя estkAstroPlanetPosVel                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkJPLPlanetPosVel                           == NULL){  fprintf(stderr,"Имя estkJPLPlanetPosVel                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkIPMPlanetPosVel                           == NULL){  fprintf(stderr,"Имя estkIPMPlanetPosVel                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkPlanetFieldAcc                            == NULL){  fprintf(stderr,"Имя estkPlanetFieldAcc                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkNorm2Unnorm                               == NULL){  fprintf(stderr,"Имя estkNorm2Unnorm                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkUnnorm2Norm                               == NULL){  fprintf(stderr,"Имя estkUnnorm2Norm                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGravModel_R                               == NULL){  fprintf(stderr,"Имя estkGravModel_R                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGravModel_MU                              == NULL){  fprintf(stderr,"Имя estkGravModel_MU                              не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGravModel_CR                              == NULL){  fprintf(stderr,"Имя estkGravModel_CR                              не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_MU_DE                                    == NULL){  fprintf(stderr,"Имя estk_MU_DE                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_R_DE                                     == NULL){  fprintf(stderr,"Имя estk_R_DE                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_EMRAT_DE                                 == NULL){  fprintf(stderr,"Имя estk_EMRAT_DE                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_AU_DE                                    == NULL){  fprintf(stderr,"Имя estk_AU_DE                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_MU_DE_fromtable                          == NULL){  fprintf(stderr,"Имя estk_MU_DE_fromtable                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_R_DE_fromtable                           == NULL){  fprintf(stderr,"Имя estk_R_DE_fromtable                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_Omega                                    == NULL){  fprintf(stderr,"Имя estk_Omega                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGetMatrixJ2000ToGRH                       == NULL){  fprintf(stderr,"Имя estkGetMatrixJ2000ToGRH                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGetMatrixGRHToJ2000                       == NULL){  fprintf(stderr,"Имя estkGetMatrixGRHToJ2000                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkExtendMatrixJ2000ToGRH                    == NULL){  fprintf(stderr,"Имя estkExtendMatrixJ2000ToGRH                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkExtendMatrixGRHToJ2000                    == NULL){  fprintf(stderr,"Имя estkExtendMatrixGRHToJ2000                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkJ2000ToGRH                                == NULL){  fprintf(stderr,"Имя estkJ2000ToGRH                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGRHToJ2000                                == NULL){  fprintf(stderr,"Имя estkGRHToJ2000                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkTEMEToJ2000                               == NULL){  fprintf(stderr,"Имя estkTEMEToJ2000                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkJ2000ToTEME                               == NULL){  fprintf(stderr,"Имя estkJ2000ToTEME                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkFIXToJ2000                                == NULL){  fprintf(stderr,"Имя estkFIXToJ2000                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkJ2000ToFIX                                == NULL){  fprintf(stderr,"Имя estkJ2000ToFIX                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkRotateJ2000ToGRH                          == NULL){  fprintf(stderr,"Имя estkRotateJ2000ToGRH                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkRotateGRHToJ2000                          == NULL){  fprintf(stderr,"Имя estkRotateGRHToJ2000                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGetMatrix_N_M                             == NULL){  fprintf(stderr,"Имя estkGetMatrix_N_M                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGetMatrixTEMEToJ2000                      == NULL){  fprintf(stderr,"Имя estkGetMatrixTEMEToJ2000                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGetMatrixJ2000ToTEME                      == NULL){  fprintf(stderr,"Имя estkGetMatrixJ2000ToTEME                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGetMatrXYZ2RNB                            == NULL){  fprintf(stderr,"Имя estkGetMatrXYZ2RNB                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_iau_pmat76                               == NULL){  fprintf(stderr,"Имя estk_iau_pmat76                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_iau_Ecliptic1980                         == NULL){  fprintf(stderr,"Имя estk_iau_Ecliptic1980                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkExtendMatrixJ2000ToTEME                   == NULL){  fprintf(stderr,"Имя estkExtendMatrixJ2000ToTEME                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkExtendMatrixTEMEToJ2000                   == NULL){  fprintf(stderr,"Имя estkExtendMatrixTEMEToJ2000                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkModDiffSV                                 == NULL){  fprintf(stderr,"Имя estkModDiffSV                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkScalSV                                    == NULL){  fprintf(stderr,"Имя estkScalSV                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkModSV                                     == NULL){  fprintf(stderr,"Имя estkModSV                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkNegSV                                     == NULL){  fprintf(stderr,"Имя estkNegSV                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDiffSV                                    == NULL){  fprintf(stderr,"Имя estkDiffSV                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkAddSV                                     == NULL){  fprintf(stderr,"Имя estkAddSV                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkCoefMultSV                                == NULL){  fprintf(stderr,"Имя estkCoefMultSV                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkVecMd                                     == NULL){  fprintf(stderr,"Имя estkVecMd                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkVecAdd                                    == NULL){  fprintf(stderr,"Имя estkVecAdd                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkVecDif                                    == NULL){  fprintf(stderr,"Имя estkVecDif                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkScal                                      == NULL){  fprintf(stderr,"Имя estkScal                                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkMod                                       == NULL){  fprintf(stderr,"Имя estkMod                                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkNorm                                      == NULL){  fprintf(stderr,"Имя estkNorm                                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkVecMul                                    == NULL){  fprintf(stderr,"Имя estkVecMul                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkCosa                                      == NULL){  fprintf(stderr,"Имя estkCosa                                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDmod                                      == NULL){  fprintf(stderr,"Имя estkDmod                                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkAnp                                       == NULL){  fprintf(stderr,"Имя estkAnp                                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkAnpm                                      == NULL){  fprintf(stderr,"Имя estkAnpm                                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkAcose                                     == NULL){  fprintf(stderr,"Имя estkAcose                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkCross                                     == NULL){  fprintf(stderr,"Имя estkCross                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkUnitv                                     == NULL){  fprintf(stderr,"Имя estkUnitv                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkMatrixMul                                 == NULL){  fprintf(stderr,"Имя estkMatrixMul                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkTransp                                    == NULL){  fprintf(stderr,"Имя estkTransp                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkTranspAB                                  == NULL){  fprintf(stderr,"Имя estkTranspAB                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGauss                                     == NULL){  fprintf(stderr,"Имя estkGauss                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkInvMatrixGauss                            == NULL){  fprintf(stderr,"Имя estkInvMatrixGauss                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_MHK_fi                                   == NULL){  fprintf(stderr,"Имя estk_MHK_fi                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_MHK                                      == NULL){  fprintf(stderr,"Имя estk_MHK                                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_inv_mat_svdz                             == NULL){  fprintf(stderr,"Имя estk_inv_mat_svdz                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_pinv_mat_svdz                            == NULL){  fprintf(stderr,"Имя estk_pinv_mat_svdz                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkYear                                      == NULL){  fprintf(stderr,"Имя estkYear                                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkMonth                                     == NULL){  fprintf(stderr,"Имя estkMonth                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDay                                       == NULL){  fprintf(stderr,"Имя estkDay                                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkHour                                      == NULL){  fprintf(stderr,"Имя estkHour                                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkMin                                       == NULL){  fprintf(stderr,"Имя estkMin                                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkSec                                       == NULL){  fprintf(stderr,"Имя estkSec                                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDSec                                      == NULL){  fprintf(stderr,"Имя estkDSec                                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGregorianDateToJulianDate                 == NULL){  fprintf(stderr,"Имя estkGregorianDateToJulianDate                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkJulianDateToGregorianDate                 == NULL){  fprintf(stderr,"Имя estkJulianDateToGregorianDate                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkFullJulianDateToJulianDate                == NULL){  fprintf(stderr,"Имя estkFullJulianDateToJulianDate                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkFullJulianDate                            == NULL){  fprintf(stderr,"Имя estkFullJulianDate                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkE2000JulianDate                           == NULL){  fprintf(stderr,"Имя estkE2000JulianDate                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkE1950JulianDate                           == NULL){  fprintf(stderr,"Имя estkE1950JulianDate                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkMJDJulianDate                             == NULL){  fprintf(stderr,"Имя estkMJDJulianDate                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkTAIminusUTC                               == NULL){  fprintf(stderr,"Имя estkTAIminusUTC                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDeltaBetweenUTC                           == NULL){  fprintf(stderr,"Имя estkDeltaBetweenUTC                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkDeltaBetweenGPS                           == NULL){  fprintf(stderr,"Имя estkDeltaBetweenGPS                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkUTCSU2UTC                                 == NULL){  fprintf(stderr,"Имя estkUTCSU2UTC                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkUTC2UTCSU                                 == NULL){  fprintf(stderr,"Имя estkUTC2UTCSU                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkAddTAISecToUTC                            == NULL){  fprintf(stderr,"Имя estkAddTAISecToUTC                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkAddTAISecToGPS                            == NULL){  fprintf(stderr,"Имя estkAddTAISecToGPS                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkLeapGPS                                   == NULL){  fprintf(stderr,"Имя estkLeapGPS                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDate2Jd                                   == NULL){  fprintf(stderr,"Имя estkDate2Jd                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkJd2Date                                   == NULL){  fprintf(stderr,"Имя estkJd2Date                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkLastBigYear                               == NULL){  fprintf(stderr,"Имя estkLastBigYear                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkNA                                        == NULL){  fprintf(stderr,"Имя estkNA                                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkN4                                        == NULL){  fprintf(stderr,"Имя estkN4                                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDayOfYear                                 == NULL){  fprintf(stderr,"Имя estkDayOfYear                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_iau_gstime1980                           == NULL){  fprintf(stderr,"Имя estk_iau_gstime1980                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkUTC2JulianDate                            == NULL){  fprintf(stderr,"Имя estkUTC2JulianDate                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_iau_getNorthPole                         == NULL){  fprintf(stderr,"Имя estk_iau_getNorthPole                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGPSZeroDate                               == NULL){  fprintf(stderr,"Имя estkGPSZeroDate                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkGLNZeroDate                               == NULL){  fprintf(stderr,"Имя estkGLNZeroDate                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_atm_ro                                   == NULL){  fprintf(stderr,"Имя estk_atm_ro                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_SunNormVectorWGS84                       == NULL){  fprintf(stderr,"Имя estk_SunNormVectorWGS84                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_atm_Get_F0_SunIndex                      == NULL){  fprintf(stderr,"Имя estk_atm_Get_F0_SunIndex                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_atm_GetFixedSunIndex                     == NULL){  fprintf(stderr,"Имя estk_atm_GetFixedSunIndex                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_atm_GetTableSunIndex                     == NULL){  fprintf(stderr,"Имя estk_atm_GetTableSunIndex                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_atm_GetAcc                               == NULL){  fprintf(stderr,"Имя estk_atm_GetAcc                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_roa1977                                  == NULL){  fprintf(stderr,"Имя estk_roa1977                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_roa1981                                  == NULL){  fprintf(stderr,"Имя estk_roa1981                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_roaMSISE                                 == NULL){  fprintf(stderr,"Имя estk_roaMSISE                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_roMars                                   == NULL){  fprintf(stderr,"Имя estk_roMars                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_msise_gtd                                == NULL){  fprintf(stderr,"Имя estk_msise_gtd                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkInitForec                                 == NULL){  fprintf(stderr,"Имя estkInitForec                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkExecForec                                 == NULL){  fprintf(stderr,"Имя estkExecForec                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkPredictMatrix                             == NULL){  fprintf(stderr,"Имя estkPredictMatrix                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkuplan                                     == NULL){  fprintf(stderr,"Имя estkuplan                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estksunpr                                     == NULL){  fprintf(stderr,"Имя estksunpr                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkView                                      == NULL){  fprintf(stderr,"Имя estkView                                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkvargr                                     == NULL){  fprintf(stderr,"Имя estkvargr                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_drvatm                                   == NULL){  fprintf(stderr,"Имя estk_drvatm                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_drvgrav                                  == NULL){  fprintf(stderr,"Имя estk_drvgrav                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_Get_AccDU                                == NULL){  fprintf(stderr,"Имя estk_Get_AccDU                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkPlanetON                                  == NULL){  fprintf(stderr,"Имя estkPlanetON                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkPlanetOFF                                 == NULL){  fprintf(stderr,"Имя estkPlanetOFF                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_SVToKepler                               == NULL){  fprintf(stderr,"Имя estk_SVToKepler                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_SVFromKepler                             == NULL){  fprintf(stderr,"Имя estk_SVFromKepler                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_SVToKeplerUniversal                      == NULL){  fprintf(stderr,"Имя estk_SVToKeplerUniversal                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_SVFromKeplerUniversal                    == NULL){  fprintf(stderr,"Имя estk_SVFromKeplerUniversal                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_InitKepler                               == NULL){  fprintf(stderr,"Имя estk_InitKepler                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_InitKeplerUniversal                      == NULL){  fprintf(stderr,"Имя estk_InitKeplerUniversal                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_InitHyperbolaKeplerUniversalOut          == NULL){  fprintf(stderr,"Имя estk_InitHyperbolaKeplerUniversalOut          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_InitHyperbolaKeplerOut                   == NULL){  fprintf(stderr,"Имя estk_InitHyperbolaKeplerOut                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_InitHyperbolaKeplerUniversalIn           == NULL){  fprintf(stderr,"Имя estk_InitHyperbolaKeplerUniversalIn           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_calc_dksi_eta_t                          == NULL){  fprintf(stderr,"Имя estk_calc_dksi_eta_t                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkLongitude                                 == NULL){  fprintf(stderr,"Имя estkLongitude                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkLatitude                                  == NULL){  fprintf(stderr,"Имя estkLatitude                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkHeight                                    == NULL){  fprintf(stderr,"Имя estkHeight                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkFLH2XYZ                                   == NULL){  fprintf(stderr,"Имя estkFLH2XYZ                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkXYZ2FLH                                   == NULL){  fprintf(stderr,"Имя estkXYZ2FLH                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkRightf                                    == NULL){  fprintf(stderr,"Имя estkRightf                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkRk8c                                      == NULL){  fprintf(stderr,"Имя estkRk8c                                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkRuku4                                     == NULL){  fprintf(stderr,"Имя estkRuku4                                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkRuku4step                                 == NULL){  fprintf(stderr,"Имя estkRuku4step                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkShampineGordon                            == NULL){  fprintf(stderr,"Имя estkShampineGordon                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkShampineGordonStep                        == NULL){  fprintf(stderr,"Имя estkShampineGordonStep                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkShampineGordonIntrp                       == NULL){  fprintf(stderr,"Имя estkShampineGordonIntrp                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDop853_InitStep                           == NULL){  fprintf(stderr,"Имя estkDop853_InitStep                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDop853                                    == NULL){  fprintf(stderr,"Имя estkDop853                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkIPMDEWriteForONBOARD                      == NULL){  fprintf(stderr,"Имя estkIPMDEWriteForONBOARD                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnReadAlmanacFromFile                   == NULL){  fprintf(stderr,"Имя estk_glnReadAlmanacFromFile                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnWriteAlmanacToFile                    == NULL){  fprintf(stderr,"Имя estk_glnWriteAlmanacToFile                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnInitAlmanacFromFile                   == NULL){  fprintf(stderr,"Имя estk_glnInitAlmanacFromFile                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnOutAlmanacToFile                      == NULL){  fprintf(stderr,"Имя estk_glnOutAlmanacToFile                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnSVFromAlmanac                         == NULL){  fprintf(stderr,"Имя estk_glnSVFromAlmanac                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gln2UniversalAlmanac                     == NULL){  fprintf(stderr,"Имя estk_gln2UniversalAlmanac                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnSVFromEphemeris                       == NULL){  fprintf(stderr,"Имя estk_glnSVFromEphemeris                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGLNrightf                                 == NULL){  fprintf(stderr,"Имя estkGLNrightf                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnCreateAlmanacFromSV                   == NULL){  fprintf(stderr,"Имя estk_glnCreateAlmanacFromSV                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_UniversalAlmanac2gln                     == NULL){  fprintf(stderr,"Имя estk_UniversalAlmanac2gln                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnRoundingAlmanac                       == NULL){  fprintf(stderr,"Имя estk_glnRoundingAlmanac                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnRoundingEphemeris                     == NULL){  fprintf(stderr,"Имя estk_glnRoundingEphemeris                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnRoundingClock                         == NULL){  fprintf(stderr,"Имя estk_glnRoundingClock                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnCreateAlmanac                         == NULL){  fprintf(stderr,"Имя estk_glnCreateAlmanac                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnInitAlmanac                           == NULL){  fprintf(stderr,"Имя estk_glnInitAlmanac                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_Almanac_gln2gps                          == NULL){  fprintf(stderr,"Имя estk_Almanac_gln2gps                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_Almanac_gps2gln                          == NULL){  fprintf(stderr,"Имя estk_Almanac_gps2gln                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnAddPeriodToAlmanac                    == NULL){  fprintf(stderr,"Имя estk_glnAddPeriodToAlmanac                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnEpochAlmanac                          == NULL){  fprintf(stderr,"Имя estk_glnEpochAlmanac                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_glnGetEphemerisEpoch                     == NULL){  fprintf(stderr,"Имя estk_glnGetEphemerisEpoch                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsReadAlmanacFromFile                   == NULL){  fprintf(stderr,"Имя estk_gpsReadAlmanacFromFile                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsWriteAlmanacToFile                    == NULL){  fprintf(stderr,"Имя estk_gpsWriteAlmanacToFile                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsInitAlmanacFromFile                   == NULL){  fprintf(stderr,"Имя estk_gpsInitAlmanacFromFile                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsOutAlmanacToFile                      == NULL){  fprintf(stderr,"Имя estk_gpsOutAlmanacToFile                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsSVFromAlmanac                         == NULL){  fprintf(stderr,"Имя estk_gpsSVFromAlmanac                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gps2UniversalAlmanac                     == NULL){  fprintf(stderr,"Имя estk_gps2UniversalAlmanac                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsSVFromEphemeris                       == NULL){  fprintf(stderr,"Имя estk_gpsSVFromEphemeris                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsAlmanacToa                            == NULL){  fprintf(stderr,"Имя estk_gpsAlmanacToa                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsCreateAlmanacFromSV                   == NULL){  fprintf(stderr,"Имя estk_gpsCreateAlmanacFromSV                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_UniversalAlmanac2gps                     == NULL){  fprintf(stderr,"Имя estk_UniversalAlmanac2gps                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsRoundingAlmanac                       == NULL){  fprintf(stderr,"Имя estk_gpsRoundingAlmanac                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsRoundingEphemeris                     == NULL){  fprintf(stderr,"Имя estk_gpsRoundingEphemeris                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsRoundingClock                         == NULL){  fprintf(stderr,"Имя estk_gpsRoundingClock                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsCreateAlmanac                         == NULL){  fprintf(stderr,"Имя estk_gpsCreateAlmanac                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsInitAlmanac                           == NULL){  fprintf(stderr,"Имя estk_gpsInitAlmanac                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsEpochAlmanac                          == NULL){  fprintf(stderr,"Имя estk_gpsEpochAlmanac                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_gpsGetEphemerisEpoch                     == NULL){  fprintf(stderr,"Имя estk_gpsGetEphemerisEpoch                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnInitUniversalAlmanacFromFile          == NULL){  fprintf(stderr,"Имя estk_glnInitUniversalAlmanacFromFile          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsInitUniversalAlmanacFromFile          == NULL){  fprintf(stderr,"Имя estk_gpsInitUniversalAlmanacFromFile          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnImproveEphemeris                      == NULL){  fprintf(stderr,"Имя estk_glnImproveEphemeris                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsImproveEphemeris                      == NULL){  fprintf(stderr,"Имя estk_gpsImproveEphemeris                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_SVFromUniversalAlmanac                   == NULL){  fprintf(stderr,"Имя estk_SVFromUniversalAlmanac                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkCreateUniversalAlmanacFromSV              == NULL){  fprintf(stderr,"Имя estkCreateUniversalAlmanacFromSV              не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_GLN_ImproveAlmanac                       == NULL){  fprintf(stderr,"Имя estk_GLN_ImproveAlmanac                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_GPS_ImproveAlmanac                       == NULL){  fprintf(stderr,"Имя estk_GPS_ImproveAlmanac                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGLNClock2CompactGLNClock                  == NULL){  fprintf(stderr,"Имя estkGLNClock2CompactGLNClock                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGPSClock2CompactGPSClock                  == NULL){  fprintf(stderr,"Имя estkGPSClock2CompactGPSClock                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkGPSION2CompactGPSION                      == NULL){  fprintf(stderr,"Имя estkGPSION2CompactGPSION                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_read_obs                             == NULL){  fprintf(stderr,"Имя estk_rnx_read_obs                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_read_head_obs                        == NULL){  fprintf(stderr,"Имя estk_rnx_read_head_obs                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_write_obs                            == NULL){  fprintf(stderr,"Имя estk_rnx_write_obs                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_write_head_obs                       == NULL){  fprintf(stderr,"Имя estk_rnx_write_head_obs                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_write_meas                           == NULL){  fprintf(stderr,"Имя estk_rnx_write_meas                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_read_meas                            == NULL){  fprintf(stderr,"Имя estk_rnx_read_meas                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_read_gln                             == NULL){  fprintf(stderr,"Имя estk_rnx_read_gln                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_write_gln                            == NULL){  fprintf(stderr,"Имя estk_rnx_write_gln                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_write_head_gln                       == NULL){  fprintf(stderr,"Имя estk_rnx_write_head_gln                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_write_Ephemeris_gln                  == NULL){  fprintf(stderr,"Имя estk_rnx_write_Ephemeris_gln                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_read_gps                             == NULL){  fprintf(stderr,"Имя estk_rnx_read_gps                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_write_gps                            == NULL){  fprintf(stderr,"Имя estk_rnx_write_gps                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_write_head_gps                       == NULL){  fprintf(stderr,"Имя estk_rnx_write_head_gps                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_write_Ephemeris_gps                  == NULL){  fprintf(stderr,"Имя estk_rnx_write_Ephemeris_gps                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_destroy_gps                          == NULL){  fprintf(stderr,"Имя estk_rnx_destroy_gps                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_destroy_gln                          == NULL){  fprintf(stderr,"Имя estk_rnx_destroy_gln                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_destroy_obs                          == NULL){  fprintf(stderr,"Имя estk_rnx_destroy_obs                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnxtoFORTRANFormat                       == NULL){  fprintf(stderr,"Имя estk_rnxtoFORTRANFormat                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_tle_Read                                 == NULL){  fprintf(stderr,"Имя estk_tle_Read                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_tle_Write                                == NULL){  fprintf(stderr,"Имя estk_tle_Write                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_tle_ExecSGP4_TEME                        == NULL){  fprintf(stderr,"Имя estk_tle_ExecSGP4_TEME                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_tle_ExecSGP4_J2000                       == NULL){  fprintf(stderr,"Имя estk_tle_ExecSGP4_J2000                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_tle_ExecSGP4_SV                          == NULL){  fprintf(stderr,"Имя estk_tle_ExecSGP4_SV                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_tle_CreateFromSV                         == NULL){  fprintf(stderr,"Имя estk_tle_CreateFromSV                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDbl2Int0                                  == NULL){  fprintf(stderr,"Имя estkDbl2Int0                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkWarning                                   == NULL){  fprintf(stderr,"Имя estkWarning                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDPrint                                    == NULL){  fprintf(stderr,"Имя estkDPrint                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDAYPrint                                  == NULL){  fprintf(stderr,"Имя estkDAYPrint                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkTIMEPrint                                 == NULL){  fprintf(stderr,"Имя estkTIMEPrint                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkAnglePrint                                == NULL){  fprintf(stderr,"Имя estkAnglePrint                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkDegreePrint                               == NULL){  fprintf(stderr,"Имя estkDegreePrint                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_PrintKepler                              == NULL){  fprintf(stderr,"Имя estk_PrintKepler                              не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkVersion                                   == NULL){  fprintf(stderr,"Имя estkVersion                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkWinToDos                                  == NULL){  fprintf(stderr,"Имя estkWinToDos                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_filesize                                 == NULL){  fprintf(stderr,"Имя estk_filesize                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_GPSEphemeris2gpsRinexEphemeris           == NULL){  fprintf(stderr,"Имя estk_GPSEphemeris2gpsRinexEphemeris           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsRinexEphemeris2GPSEphemeris           == NULL){  fprintf(stderr,"Имя estk_gpsRinexEphemeris2GPSEphemeris           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_GLNEphemeris2glnRinexEphemeris           == NULL){  fprintf(stderr,"Имя estk_GLNEphemeris2glnRinexEphemeris           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnRinexEphemeris2GLNEphemeris           == NULL){  fprintf(stderr,"Имя estk_glnRinexEphemeris2GLNEphemeris           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_GPSEphemeris2CompactEphemeris            == NULL){  fprintf(stderr,"Имя estk_GPSEphemeris2CompactEphemeris            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsRinexEphemeris2CompactEphemeris       == NULL){  fprintf(stderr,"Имя estk_gpsRinexEphemeris2CompactEphemeris       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_CompactEphemeris2GPSEphemeris            == NULL){  fprintf(stderr,"Имя estk_CompactEphemeris2GPSEphemeris            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsCompactEphemeris2RinexEphemeris       == NULL){  fprintf(stderr,"Имя estk_gpsCompactEphemeris2RinexEphemeris       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_GLNEphemeris2CompactEphemeris            == NULL){  fprintf(stderr,"Имя estk_GLNEphemeris2CompactEphemeris            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnRinexEphemeris2CompactEphemeris       == NULL){  fprintf(stderr,"Имя estk_glnRinexEphemeris2CompactEphemeris       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_CompactEphemeris2GLNEphemeris            == NULL){  fprintf(stderr,"Имя estk_CompactEphemeris2GLNEphemeris            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnCompactEphemeris2RinexEphemeris       == NULL){  fprintf(stderr,"Имя estk_glnCompactEphemeris2RinexEphemeris       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_read_Ephemeris_gps                   == NULL){  fprintf(stderr,"Имя estk_rnx_read_Ephemeris_gps                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_read_Ephemeris_gln                   == NULL){  fprintf(stderr,"Имя estk_rnx_read_Ephemeris_gln                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpsEpochCompactEphemeris                 == NULL){  fprintf(stderr,"Имя estk_gpsEpochCompactEphemeris                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glnEpochCompactEphemeris                 == NULL){  fprintf(stderr,"Имя estk_glnEpochCompactEphemeris                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_GLNAlmanac2CompactAlmanac                == NULL){  fprintf(stderr,"Имя estk_GLNAlmanac2CompactAlmanac                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_CompactAlmanac2GLNAlmanac                == NULL){  fprintf(stderr,"Имя estk_CompactAlmanac2GLNAlmanac                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_GPSAlmanac2CompactAlmanac                == NULL){  fprintf(stderr,"Имя estk_GPSAlmanac2CompactAlmanac                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_CompactAlmanac2GPSAlmanac                == NULL){  fprintf(stderr,"Имя estk_CompactAlmanac2GPSAlmanac                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_msise_mod                                == NULL){  fprintf(stderr,"Имя estk_msise_mod                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_msise_lg10                               == NULL){  fprintf(stderr,"Имя estk_msise_lg10                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpscode_Page                             == NULL){  fprintf(stderr,"Имя estk_gpscode_Page                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpscode_Parity                           == NULL){  fprintf(stderr,"Имя estk_gpscode_Parity                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_gpscode_Parity300                        == NULL){  fprintf(stderr,"Имя estk_gpscode_Parity300                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpscode_Page1                            == NULL){  fprintf(stderr,"Имя estk_gpscode_Page1                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpscode_Page2                            == NULL){  fprintf(stderr,"Имя estk_gpscode_Page2                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpscode_Page3                            == NULL){  fprintf(stderr,"Имя estk_gpscode_Page3                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpscode_Page4                            == NULL){  fprintf(stderr,"Имя estk_gpscode_Page4                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpscode_Page5                            == NULL){  fprintf(stderr,"Имя estk_gpscode_Page5                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpscode_PutBit                           == NULL){  fprintf(stderr,"Имя estk_gpscode_PutBit                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpscode_GetBit                           == NULL){  fprintf(stderr,"Имя estk_gpscode_GetBit                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_CadrString                       == NULL){  fprintf(stderr,"Имя estk_glncode_CadrString                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_String1                          == NULL){  fprintf(stderr,"Имя estk_glncode_String1                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_String2                          == NULL){  fprintf(stderr,"Имя estk_glncode_String2                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_String3                          == NULL){  fprintf(stderr,"Имя estk_glncode_String3                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_String4                          == NULL){  fprintf(stderr,"Имя estk_glncode_String4                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_String5                          == NULL){  fprintf(stderr,"Имя estk_glncode_String5                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_String6                          == NULL){  fprintf(stderr,"Имя estk_glncode_String6                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_String7                          == NULL){  fprintf(stderr,"Имя estk_glncode_String7                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_String6_1                        == NULL){  fprintf(stderr,"Имя estk_glncode_String6_1                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_String7_1                        == NULL){  fprintf(stderr,"Имя estk_glncode_String7_1                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_Check_Sums                       == NULL){  fprintf(stderr,"Имя estk_glncode_Check_Sums                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_ParityWord16                     == NULL){  fprintf(stderr,"Имя estk_glncode_ParityWord16                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_PutBit                           == NULL){  fprintf(stderr,"Имя estk_glncode_PutBit                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_GetBit                           == NULL){  fprintf(stderr,"Имя estk_glncode_GetBit                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_Codebit20                        == NULL){  fprintf(stderr,"Имя estk_glncode_Codebit20                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_glncode_CreateSuperCadr                  == NULL){  fprintf(stderr,"Имя estk_glncode_CreateSuperCadr                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpscode_CreateSuperCadr                  == NULL){  fprintf(stderr,"Имя estk_gpscode_CreateSuperCadr                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_gpscode_PutGPSAlmanac2Subframe           == NULL){  fprintf(stderr,"Имя estk_gpscode_PutGPSAlmanac2Subframe           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_TestViewHKAFromEarth                     == NULL){  fprintf(stderr,"Имя estk_TestViewHKAFromEarth                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_TestViewHKADiagramm                      == NULL){  fprintf(stderr,"Имя estk_TestViewHKADiagramm                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_LightEquation                            == NULL){  fprintf(stderr,"Имя estk_LightEquation                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_getMatrCKIP2WGS84                        == NULL){  fprintf(stderr,"Имя estk_getMatrCKIP2WGS84                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_LightEquation_KA_IP                      == NULL){  fprintf(stderr,"Имя estk_LightEquation_KA_IP                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_LightEquation_IP_KA                      == NULL){  fprintf(stderr,"Имя estk_LightEquation_IP_KA                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estkSubstr                                    == NULL){  fprintf(stderr,"Имя estkSubstr                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMA_ReadFromFile                        == NULL){  fprintf(stderr,"Имя estk_KAMA_ReadFromFile                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMA_WriteToFile                         == NULL){  fprintf(stderr,"Имя estk_KAMA_WriteToFile                         не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMA2INTR                                == NULL){  fprintf(stderr,"Имя estk_KAMA2INTR                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_INTR2KAMA                                == NULL){  fprintf(stderr,"Имя estk_INTR2KAMA                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMAINTR_Write                           == NULL){  fprintf(stderr,"Имя estk_KAMAINTR_Write                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMAINTR_Read                            == NULL){  fprintf(stderr,"Имя estk_KAMAINTR_Read                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMAINTR_Monot                           == NULL){  fprintf(stderr,"Имя estk_KAMAINTR_Monot                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMAINTR_Statistic                       == NULL){  fprintf(stderr,"Имя estk_KAMAINTR_Statistic                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMA_StatMas                             == NULL){  fprintf(stderr,"Имя estk_KAMA_StatMas                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMA_PrintKIAM                           == NULL){  fprintf(stderr,"Имя estk_KAMA_PrintKIAM                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMAINTR_PrintNev                        == NULL){  fprintf(stderr,"Имя estk_KAMAINTR_PrintNev                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMAINTR_Nev                             == NULL){  fprintf(stderr,"Имя estk_KAMAINTR_Nev                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMAINTR_BreakGST                        == NULL){  fprintf(stderr,"Имя estk_KAMAINTR_BreakGST                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMA_Func_V                              == NULL){  fprintf(stderr,"Имя estk_KAMA_Func_V                              не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMA_Func_R                              == NULL){  fprintf(stderr,"Имя estk_KAMA_Func_R                              не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_KAMA_Improve                             == NULL){  fprintf(stderr,"Имя estk_KAMA_Improve                             не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_FORM_Write                               == NULL){  fprintf(stderr,"Имя estk_FORM_Write                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_FORM_Read                                == NULL){  fprintf(stderr,"Имя estk_FORM_Read                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_FORM_Monot                               == NULL){  fprintf(stderr,"Имя estk_FORM_Monot                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_FORM100_ReadFromFile                     == NULL){  fprintf(stderr,"Имя estk_FORM100_ReadFromFile                     не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_FORM43_ReadFromFile                      == NULL){  fprintf(stderr,"Имя estk_FORM43_ReadFromFile                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_gpscode_CreateCadr                       == NULL){  fprintf(stderr,"Имя estk_gpscode_CreateCadr                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_glncode_CreateCadr                       == NULL){  fprintf(stderr,"Имя estk_glncode_CreateCadr                       не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkTideMoonSun                               == NULL){  fprintf(stderr,"Имя estkTideMoonSun                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_varsp                                    == NULL){  fprintf(stderr,"Имя estk_varsp                                    не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_AZ_GAMMA_R_V_A                           == NULL){  fprintf(stderr,"Имя estk_AZ_GAMMA_R_V_A                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_read_head_gps                        == NULL){  fprintf(stderr,"Имя estk_rnx_read_head_gps                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  if(estk_rnx_read_head_gln                        == NULL){  fprintf(stderr,"Имя estk_rnx_read_head_gln                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkOpenFile                                  == NULL){  fprintf(stderr,"Имя estkOpenFile                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkCloseFile                                 == NULL){  fprintf(stderr,"Имя estkCloseFile                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_UT1minusUTC_OFF                          == NULL){  fprintf(stderr,"Имя estk_UT1minusUTC_OFF                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_Polus_OFF                                == NULL){  fprintf(stderr,"Имя estk_Polus_OFF                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_TAIminusUTC_OFF                          == NULL){  fprintf(stderr,"Имя estk_TAIminusUTC_OFF                          не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_UT1minusUTC_ON                           == NULL){  fprintf(stderr,"Имя estk_UT1minusUTC_ON                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_Polus_ON                                 == NULL){  fprintf(stderr,"Имя estk_Polus_ON                                 не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_TAIminusUTC_ON                           == NULL){  fprintf(stderr,"Имя estk_TAIminusUTC_ON                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_GravDim                                  == NULL){  fprintf(stderr,"Имя estk_GravDim                                  не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkUTC2Quarter                               == NULL){  fprintf(stderr,"Имя estkUTC2Quarter                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estk_glnB1B2KP                                == NULL){  fprintf(stderr,"Имя estk_glnB1B2KP                                не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkNextLeapGPS                               == NULL){  fprintf(stderr,"Имя estkNextLeapGPS                               не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkSetTAISecToQuarter                        == NULL){  fprintf(stderr,"Имя estkSetTAISecToQuarter                        не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkDeltaBetweenGLN                           == NULL){  fprintf(stderr,"Имя estkDeltaBetweenGLN                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkAddTAISecToGLN                            == NULL){  fprintf(stderr,"Имя estkAddTAISecToGLN                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkUTC2GLN                                   == NULL){  fprintf(stderr,"Имя estkUTC2GLN                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkGLN2UTC                                   == NULL){  fprintf(stderr,"Имя estkGLN2UTC                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkDeltaBetweenGPS                           == NULL){  fprintf(stderr,"Имя estkDeltaBetweenGPS                           не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkAddTAISecToGPS                            == NULL){  fprintf(stderr,"Имя estkAddTAISecToGPS                            не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkUTC2GPS                                   == NULL){  fprintf(stderr,"Имя estkUTC2GPS                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkGPS2UTC                                   == NULL){  fprintf(stderr,"Имя estkGPS2UTC                                   не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }
  //if(estkLastDate_TableTaiUtc                      == NULL){  fprintf(stderr,"Имя estkLastDate_TableTaiUtc                      не определено!"); ::FreeLibrary(estk_bc50_dll); return estkError; }

  return estkOk;
}

void estkdll_Destroy(void){ ::FreeLibrary(estk_bc50_dll); } //Освобождение библиотеки DLL


