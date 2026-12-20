#pragma once
// Generated from the firmware plugins' own interface tables. Every getter reads a simulated value.
#include <QtCore>
#include <QAbstractVideoSurface>
#include <QVideoFrame>
#include <QQuickItem>
#include "simstore.h"

class VehicleEvent : public QQuickItem {
 Q_OBJECT
public:
 enum PLATFORM_MODEL { PLATFORM_MODE_NONE=0, PLATFORM_MODE_T113=1, PLATFORM_MODE_T507=2 }; Q_ENUM(PLATFORM_MODEL)
 enum CANBOX_VENDOR { CANBOX_VENDOR_NONE=0, CANBOX_VENDOR_JLY=1, CANBOX_VENDOR_DSXW=2, CANBOX_VENDOR_TESLA=3, CANBOX_VENDOR_LZ=4, CANBOX_VENDOR_XCI=5, CANBOX_VENDOR_XCI_BENZ=6, CANBOX_VENDOR_XCI_MASERATI=7, CANBOX_VENDOR_XCI_RESERVED1=8, CANBOX_VENDOR_XCI_RESERVED2=9, CANBOX_VENDOR_XCI_RESERVED3=10, CANBOX_VENDOR_ZHTD_MUSTANG=11, CANBOX_VENDOR_ZHTD_EXPOLRER=12, CANBOX_VENDOR_ZHTD_ACCORD=13, CANBOX_VENDOR_ZHTD_RR=14, CANBOX_VENDOR_ZHTD_RESERVED1=15, CANBOX_VENDOR_ZHTD_RESERVED2=16, CANBOX_VENDOR_ZHTD_RESERVED7=17, CANBOX_VENDOR_ZHTD_RESERVED8=18, CANBOX_VENDOR_ZHTD_RESERVED9=19, CANBOX_VENDOR_LHT=20, CANBOX_VENDOR_LHT_RESERVED1=21, CANBOX_VENDOR_LHT_RESERVED2=22, CANBOX_VENDOR_LHT_RESERVED3=23, CANBOX_VENDOR_LHT_RESERVED4=24, CANBOX_VENDOR_XFY=25, CANBOX_VENDOR_XFY_RESERVED1=26, CANBOX_VENDOR_XFY_RESERVED2=27, CANBOX_VENDOR_XFY_RESERVED3=28, CANBOX_VENDOR_XFY_RESERVED4=29, CANBOX_VENDOR_KYC=30 }; Q_ENUM(CANBOX_VENDOR)
 enum _INFO_INQUIRE_ { INFO_INQUIRE_ALARM=2, INFO_INQUIRE_SYSTEM=5, INFO_INQUIRE_FUEL=6, INFO_INQUIRE_TRIP=8, INFO_INQUIRE_TPMS=10, INFO_INQUIRE_DOOR=11, INFO_INQUIRE_WATER=21, INFO_INQUIRE_VEHICLES=56, INFO_INQUIRE_SINCE_RESET=12, INFO_INQUIRE_SINCE_REFUELING=13, INFO_INQUIRE_SINCE_START=14, INFO_INQUIRE_ECO=15, INFO_INQUIRE_LPK=17, INFO_INQUIRE_CRUISE=19, INFO_INQUIRE_RTC=50, INFO_INQUIRE_GEAR=51, INFO_INQUIRE_BRIGHTNESS=24, INFO_INQUIRE_MASERATI_SETUP=25, INFO_INQUIRE_BENZ_E260L_SETUP=32, INFO_INQUIRE_CHASSIS=33, INFO_INQUIRE_RADAR=34, INFO_INQUIRE_MAINTENANCE=54, INFO_INQUIRE_OVERSPEED=55, INFO_INQUIRE_EPS=38, INFO_INQUIRE_VERSION=48, INFO_INQUIRE_UNIT=57, INFO_INQUIRE_MUSTANG_SETUP=58, INFO_INQUIRE_MUSTANG_GAGUE=59, INFO_INQUIRE_MUSTANG_TRACKAPPS=60, INFO_INQUIRE_MUSTANG_DRIVING=61, INFO_INQUIRE_NISSAN_DRIVING=66, INFO_INQUIRE_NISSAN_VEHICLE=67, INFO_INQUIRE_SENIOR_SETUP=136, INFO_INQUIRE_SHELLCMD=253, INFO_INQUIRE_MCU_UPDATE=255 }; Q_ENUM(_INFO_INQUIRE_)
 enum _CFG_INQUIRE_ { CFG_INQUIRE_DRIVEMODE=4, CFG_INQUIRE_TRUCKS_SETTING=17, CFG_INQUIRE_CURRENT_MEDIAINFO=26, CFG_INQUIRE_MEDIALIST_INFO=27, CFG_INQUIRE_BENZ_LAMP=15, CFG_INQUIRE_BENZ_INFO=16, CFG_INQUIRE_BENZ_S600_SETTING=35, CFG_INQUIRE_BENZ_ADBLUE=49, CFG_INQUIRE_BENZ_ECO=51, CFG_INQUIRE_BENZ_LKAS_LDWS=52, CFG_INQUIRE_BENZ_ACC=54, CFG_INQUIRE_BENZ_C_SETTING=48, CFG_INQUIRE_BENZ_ALL_SETTING=170, CFG_INQUIRE_ATTENTION_ASSIST=63, CFG_INQUIRE_BMW_SETTING=33, CFG_INQUIRE_BMW_M_SETTING=36, CFG_INQUIRE_ENGOIL_INFO=34 }; Q_ENUM(_CFG_INQUIRE_)
 enum TPMS_ { TPMS_LF=0, TPMS_RF=1, TPMS_LR=2, TPMS_RR=3, TPMS_BACKUP=4 }; Q_ENUM(TPMS_)
 enum NOTIFY { NOTIFY_COMMON=0, NOTIFY_BMW=1 }; Q_ENUM(NOTIFY)
 enum SWC_HOLD { SWC_COMMON_HOLD=0, SWC_LONG_HOLD=1 }; Q_ENUM(SWC_HOLD)
 enum DOOR_STATE { DOOR_STATE_LF=0, DOOR_STATE_RF=1, DOOR_STATE_LR=2, DOOR_STATE_RR=3, DOOR_STATE_TRUNK=4, DOOR_STATE_HOOD=5 }; Q_ENUM(DOOR_STATE)
 enum SINCE_ { SINCE_RESET=0, SINCE_REFUELING=1, SINCE_START=2 }; Q_ENUM(SINCE_)
 enum RADAR_FRONT { RADAR_FRONT_L=0, RADAR_FRONT_LM=1, RADAR_FRONT_C=2, RADAR_FRONT_RM=3, RADAR_FRONT_R=4 }; Q_ENUM(RADAR_FRONT)
 enum RADAR_REAR { RADAR_REAR_L=0, RADAR_REAR_LM=1, RADAR_REAR_C=2, RADAR_REAR_RM=3, RADAR_REAR_R=4 }; Q_ENUM(RADAR_REAR)
 enum MEDIA_TYPE { MEDIAP_TYPE_MUSIC=0, MEDIAP_TYPE_VIDEO=1, MEDIAP_TYPE_IMAGE=2, MEDIAP_TYPE_MCU=3, MEDIAP_TYPE_SYSTEM=4, MEDIAP_TYPE_CAN=5, MEDIAP_TYPE_SHELL=6, MEDIAP_TYPE_NONE=7 }; Q_ENUM(MEDIA_TYPE)
 enum STORAGE_TYPE { STORAGE_TYPE_LOCAL=0, STORAGE_TYPE_USB=1, STORAGE_TYPE_SD=2, STORAGE_TYPE_NONE=3 }; Q_ENUM(STORAGE_TYPE)
 enum CAMERA_VIEW { CAMERA_VIEW_NONE=0, CAMERA_VIEW_FRONT=1, CAMERA_VIEW_REAR=2, CAMERA_VIEW_LEFT=4, CAMERA_VIEW_RIGHT=8, CAMERA_VIEW_HDMI=16 }; Q_ENUM(CAMERA_VIEW)
 enum CAMERA_MODE { CAMERA_MODE_NONE=0, CAMERA_MODE_720P=1, CAMERA_MODE_1080P=2, CAMERA_MODE_NTSC=3, CAMERA_MODE_PAL=4 }; Q_ENUM(CAMERA_MODE)
 enum GYRO_VENDOR { GYRO_VENDOR_NONE=0, GYRO_VENDOR_LIS3DH=1, GYRO_VENDOR_LIS3DH_18=2 }; Q_ENUM(GYRO_VENDOR)
 enum PRESSURE_VENDOR { PRESSURE_VENDOR_NONE=0, PRESSURE_VENDOR_LPS22HH=1 }; Q_ENUM(PRESSURE_VENDOR)
 enum NMEA_TYPE { NMEA_TYPE_GGA=0, NMEA_TYPE_GSA=1, NMEA_TYPE_RMC=2, NMEA_TYPE_GSV=3, NMEA_TYPE_ZDA=4, NMEA_TYPE_VTG=5, NMEA_TYPE_TXT=6 }; Q_ENUM(NMEA_TYPE)
 Q_PROPERTY(QAbstractVideoSurface* videoSurface MEMBER p_videoSurface)
 Q_PROPERTY(int followUnit MEMBER p_followUnit)
 Q_PROPERTY(int vendor MEMBER p_vendor)
 Q_PROPERTY(int dashboard MEMBER p_dashboard)
 Q_PROPERTY(int verification MEMBER p_verification)
 Q_PROPERTY(int drivingModeEnabled MEMBER p_drivingModeEnabled)
 Q_PROPERTY(int drivingModeIndex MEMBER p_drivingModeIndex)
 Q_PROPERTY(int camera MEMBER p_camera)
 Q_PROPERTY(int cameraRender MEMBER p_cameraRender)
 Q_PROPERTY(int hdmi MEMBER p_hdmi)
 Q_PROPERTY(int port MEMBER p_port)
 Q_PROPERTY(int baudrate MEMBER p_baudrate)
 Q_PROPERTY(int debug MEMBER p_debug)
 Q_PROPERTY(int notifyType MEMBER p_notifyType)
 Q_PROPERTY(int swcHoldType MEMBER p_swcHoldType)
 Q_PROPERTY(QString debugFilter MEMBER p_debugFilter)
 Q_PROPERTY(int gpsPort MEMBER p_gpsPort)
 Q_PROPERTY(int gpsBaudrate MEMBER p_gpsBaudrate)
 Q_PROPERTY(QString gpsEnablePin MEMBER p_gpsEnablePin)
 Q_PROPERTY(int timezone MEMBER p_timezone)
 Q_PROPERTY(int hudPort MEMBER p_hudPort)
 Q_PROPERTY(int hudBaudrate MEMBER p_hudBaudrate)
 Q_PROPERTY(QString hudVersion MEMBER p_hudVersion)
 Q_PROPERTY(QString hudMd5sum MEMBER p_hudMd5sum)
 Q_PROPERTY(int gyroBus MEMBER p_gyroBus)
 Q_PROPERTY(int gyroVendor MEMBER p_gyroVendor)
 Q_PROPERTY(int gyroCalib MEMBER p_gyroCalib)
 Q_PROPERTY(int gyroExchange MEMBER p_gyroExchange)
 Q_PROPERTY(QString gyroEnablePin MEMBER p_gyroEnablePin)
 Q_PROPERTY(int pressureBus MEMBER p_pressureBus)
 Q_PROPERTY(int pressureVendor MEMBER p_pressureVendor)
 Q_PROPERTY(int brightnessMin MEMBER p_brightnessMin)
 Q_PROPERTY(int brightnessMax MEMBER p_brightnessMax)
 Q_PROPERTY(int brightnessVendor MEMBER p_brightnessVendor)
 Q_PROPERTY(int mediaInfoUTF MEMBER p_mediaInfoUTF)
 Q_PROPERTY(int portrait MEMBER p_portrait)
 Q_PROPERTY(int splashEnd MEMBER p_splashEnd)
 Q_PROPERTY(int simulation MEMBER p_simulation)
 Q_PROPERTY(int nologo MEMBER p_nologo)
 Q_PROPERTY(int showImage MEMBER p_showImage)
 Q_PROPERTY(int scannerVendor MEMBER p_scannerVendor)
 Q_PROPERTY(int scannerProduct MEMBER p_scannerProduct)
 Q_PROPERTY(QString scannerName MEMBER p_scannerName)
 Q_PROPERTY(QString shutdownAnimation MEMBER p_shutdownAnimation)
 Q_PROPERTY(QString bootAnimation MEMBER p_bootAnimation)
 Q_PROPERTY(QString alarmSoundEnabed MEMBER p_alarmSoundEnabed)
 Q_PROPERTY(QString alarmSoundFiles MEMBER p_alarmSoundFiles)
 Q_PROPERTY(QString systemUpdFiles MEMBER p_systemUpdFiles)
 Q_PROPERTY(QString mcuUpdFiles MEMBER p_mcuUpdFiles)
 Q_PROPERTY(QString btUpdFiles MEMBER p_btUpdFiles)
 Q_PROPERTY(QString shellFiles MEMBER p_shellFiles)
 QAbstractVideoSurface* p_videoSurface{};
 int p_followUnit{};
 int p_vendor{};
 int p_dashboard{};
 int p_verification{};
 int p_drivingModeEnabled{};
 int p_drivingModeIndex{};
 int p_camera{};
 int p_cameraRender{};
 int p_hdmi{};
 int p_port{};
 int p_baudrate{};
 int p_debug{};
 int p_notifyType{};
 int p_swcHoldType{};
 QString p_debugFilter{};
 int p_gpsPort{};
 int p_gpsBaudrate{};
 QString p_gpsEnablePin{};
 int p_timezone{};
 int p_hudPort{};
 int p_hudBaudrate{};
 QString p_hudVersion{};
 QString p_hudMd5sum{};
 int p_gyroBus{};
 int p_gyroVendor{};
 int p_gyroCalib{};
 int p_gyroExchange{};
 QString p_gyroEnablePin{};
 int p_pressureBus{};
 int p_pressureVendor{};
 int p_brightnessMin{};
 int p_brightnessMax{};
 int p_brightnessVendor{};
 int p_mediaInfoUTF{};
 int p_portrait{};
 int p_splashEnd{};
 int p_simulation{};
 int p_nologo{};
 int p_showImage{};
 int p_scannerVendor{};
 int p_scannerProduct{};
 QString p_scannerName{};
 QString p_shutdownAnimation{};
 QString p_bootAnimation{};
 QString p_alarmSoundEnabed{};
 QString p_alarmSoundFiles{};
 QString p_systemUpdFiles{};
 QString p_mcuUpdFiles{};
 QString p_btUpdFiles{};
 QString p_shellFiles{};
 explicit VehicleEvent(QQuickItem*p=nullptr):QQuickItem(p){ Sim::self().attach(this); }
signals:
 void newVideoFrame(QVideoFrame a0);
 void newVideoFrame2(int a0, int a1, int a2);
 void readyNotify();
 void activitedNotify();
 void splashEndNotify();
 void shutdownSplashEndNotify();
 void messageInfo();
 void shellEndNotify();
 void p2pReadyNotify();
 void uartRxInfoNotify();
 void uartTxInfoNotify();
 void mcuDebugNotify();
 void scannerInfoNotify();
 void swcInfoNotify();
 void brightInfoNotify();
 void sinceStartInfoNotify();
 void sinceResetInfoNotify();
 void sinceRefuelingInfoNotify();
 void tripTypeInfoNotify(int a0);
 void unitInfoNotify();
 void speedInfoNotify();
 void fuelInfoNotify();
 void dashboardInfoNotify();
 void vehicleInfoNotify();
 void tripInfoNotify();
 void tpmsInfoNotify();
 void ecoInfoNotify();
 void lpkInfoNotify();
 void idleInfoNotify();
 void cruiseInfoNotify();
 void waterInfoNotify();
 void radarInfoNotify();
 void trackInfoNotify();
 void gearInfoNotify();
 void accInfoNotify();
 void turnLightInfoNotify();
 void overSpeedWarningNotify();
 void hudDeviceNotify();
 void hudInfoNotify(int a0, int a1);
 void hudSetupInfoNotify();
 void maintentInfoNotify();
 void audiMaintentInfoNotify();
 void alarmInfoNotify();
 void notifyInfoNotify();
 void notifyInfoNotify2(int a0);
 void notifyCloseInfo();
 void dialog2InfoNotify();
 void doorInfoNotify();
 void rtcInfoNotify();
 void shellInfoNotify();
 void crawlInfoNotify();
 void bsmInfoNotify();
 void pcsInfoNotify();
 void roadModeInfoNotify();
 void driverModeInfoNotify();
 void parkingAssistInfoNotify();
 void steeringInfoNotify();
 void mustangInfoNotify2(int a0, int a1, int a2, int a3);
 void fordMyKeyInfoNotify();
 void mustangTrackAppInfoNotify();
 void iDriveInfoNotify(int a0, int a1);
 void fourWDInfoNotify();
 void pbdInfoNotify();
 void rearHvacInfoNotify();
 void ledInfoNotify();
 void drivingAssistInfoNotify();
 void doorBuzzerInfoNotify();
 void rearWindowInfoNotify();
 void rsaInfoNotify();
 void tmnInfoNotify();
 void chassisInfoNotify();
 void ldaInfoNotify();
 void benzLampInfoNotify();
 void benzSetupInfoNotify();
 void jeepInfoNotify();
 void oilMeterInfoNotify();
 void trucksInfoNotify();
 void trucksShiftInfoNotify();
 void trucksTrailerInfoNotify();
 void fordTrailerInfoNotify();
 void fiatInfoNotify();
 void mustangInfoNotify();
 void expolrerInfoNotify();
 void ambientLightInfoNotify();
 void fordInfoNotify();
 void fordDefInfoNotify();
 void fordReptorInfoNotify();
 void offRoadInfoNotify();
 void gmcInfoNotify();
 void mediaCurrentInfoNotify();
 void mediaListInfoNotify();
 void naviInfoNotify();
 void dialogInfoNotify();
 void powerRecycleInfoNotify();
 void adblueInfoNotify();
 void pwsInfoNotify();
 void dpcInfoNotify();
 void bmwSetupInfoNotify();
 void bmwMSetupInfoNotify();
 void benzS600SetupInfoNotify();
 void benzCSetupInfoNotify();
 void benzAdblueInfoNotify();
 void benzCGearInfoNotify();
 void benzCEcoInfoNotify();
 void benzLdaInfoNotify();
 void benzCRadarInfoNotify();
 void benzAccInfoNotify();
 void attentionAssistNotify();
 void benzChassisInfoNotify();
 void benzAllSetupInfoNotify();
 void nissanSetupInfoNotify();
 void xciNotifyInfoNotify();
 void socInfoNotify();
 void teslaAccInfoNotify();
 void cellPowerInfoNotify();
 void chargingStateInfoNotify();
 void energeInfoNotify();
 void cellInfoNotify();
 void brickInfoNotify();
 void autoPilotInfoNotify();
 void blindInfoNotify();
 void maseratiInfoNotify();
 void nissanInfoNotify();
 void gtrInfoNotify();
 void cameraStatsNotify();
 void cameraLockNotify();
 void cameraRequestViewParam();
 void drivingModeAnimationRequestViewParam();
 void drivingModeAnimationState();
 void usbMountStateChanged();
 void sdMountStateChanged();
 void collectionReadyNotify();
 void collectionUpdateFileNotify();
 void usbUpdateFileNotify();
 void sdUpdateFileNotify();
 void mcuMessageNotify();
 void mcuColdIapNotify();
 void mcuUpdateStatusNotify();
 void mcuUpdatePercentageNotify();
 void collectionMediaFileNotify();
 void usbMediaFileNotify();
 void gpsLatLongInfoNotify();
 void gpsAltitudeInfoNotify();
 void gpsDateTimeInfoNotify();
 void gpsBearingInfoNotify();
 void gpsAccuracyInfoNotify();
 void gpsSNRInfoNotify();
 void pitchRollNotify();
 void gForceNotify();
 void pressureNotify();
 void versionNotify();
 void factoryNotify();
 void hudVersionNotify(QString a0);
 void hondaMaintentInfoNotify();
 void hondaTrafficInfoNotify();
 void kycCommonAlarmInfoNotify();
 void falconInfoNotify();
 void shelbyInfoNotify();
 void hondaSetupInfoNotify();
public:
 Q_INVOKABLE void onNewVideoFrameReceived2(int a0, int a1, int a2) { Sim::self().call("VehicleEvent","onNewVideoFrameReceived2",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE void videoOutput(int a0, int a1, int a2) { Sim::self().call("VehicleEvent","videoOutput",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE int getActivited() { return Sim::self().call("VehicleEvent","getActivited",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGyroDevice() { return Sim::self().call("VehicleEvent","getGyroDevice",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGnssDevice() { return Sim::self().call("VehicleEvent","getGnssDevice",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getPressureDevice() { return Sim::self().call("VehicleEvent","getPressureDevice",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCsiDevice() { return Sim::self().call("VehicleEvent","getCsiDevice",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMfiDevice() { return Sim::self().call("VehicleEvent","getMfiDevice",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getWlanDevice() { return Sim::self().call("VehicleEvent","getWlanDevice",QVariantList{}).value<int>(); }
 Q_INVOKABLE QString getWlanIp() { return Sim::self().call("VehicleEvent","getWlanIp",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getWlanNetmask() { return Sim::self().call("VehicleEvent","getWlanNetmask",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getWlanMac() { return Sim::self().call("VehicleEvent","getWlanMac",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getP2pIp() { return Sim::self().call("VehicleEvent","getP2pIp",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getP2pNetmask() { return Sim::self().call("VehicleEvent","getP2pNetmask",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getP2pMac() { return Sim::self().call("VehicleEvent","getP2pMac",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getPluginsVersion() { return Sim::self().call("VehicleEvent","getPluginsVersion",QVariantList{}).value<QString>(); }
 Q_INVOKABLE void adb(int a0) { Sim::self().call("VehicleEvent","adb",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void reboot() { Sim::self().call("VehicleEvent","reboot",QVariantList{}); }
 Q_INVOKABLE void p2p(int a0) { Sim::self().call("VehicleEvent","p2p",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void ssh(int a0) { Sim::self().call("VehicleEvent","ssh",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void shell(QString a0) { Sim::self().call("VehicleEvent","shell",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void splash(QString a0) { Sim::self().call("VehicleEvent","splash",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void backlight(int a0, QString a1) { Sim::self().call("VehicleEvent","backlight",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void capture(int a0, QString a1) { Sim::self().call("VehicleEvent","capture",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setSplashEnd(int a0) { Sim::self().call("VehicleEvent","setSplashEnd",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setIntoDash(int a0) { Sim::self().call("VehicleEvent","setIntoDash",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE QString getUartRxData() { return Sim::self().call("VehicleEvent","getUartRxData",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getUartTxData() { return Sim::self().call("VehicleEvent","getUartTxData",QVariantList{}).value<QString>(); }
 Q_INVOKABLE void infoInquire(int a0) { Sim::self().call("VehicleEvent","infoInquire",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void infoInquire_zhtd(int a0, int a1, int a2) { Sim::self().call("VehicleEvent","infoInquire_zhtd",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE void seniorInfoInquire(int a0, int a1) { Sim::self().call("VehicleEvent","seniorInfoInquire",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void cfgInfoInquire(int a0) { Sim::self().call("VehicleEvent","cfgInfoInquire",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getAlarmMax() { return Sim::self().call("VehicleEvent","getAlarmMax",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAlarm(int a0) { return Sim::self().call("VehicleEvent","getAlarm",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE QString getNotifyInfo() { return Sim::self().call("VehicleEvent","getNotifyInfo",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getDialogNotifyInfo() { return Sim::self().call("VehicleEvent","getDialogNotifyInfo",QVariantList{}).value<QString>(); }
 Q_INVOKABLE int getCloseNotifyId() { return Sim::self().call("VehicleEvent","getCloseNotifyId",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getNotifyIsEmpty() { return Sim::self().call("VehicleEvent","getNotifyIsEmpty",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getShellCmdDuration() { return Sim::self().call("VehicleEvent","getShellCmdDuration",QVariantList{}).value<int>(); }
 Q_INVOKABLE QString getShellCmdInfo() { return Sim::self().call("VehicleEvent","getShellCmdInfo",QVariantList{}).value<QString>(); }
 Q_INVOKABLE void setDialog2(int a0) { Sim::self().call("VehicleEvent","setDialog2",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE QString getDialog2Info() { return Sim::self().call("VehicleEvent","getDialog2Info",QVariantList{}).value<QString>(); }
 Q_INVOKABLE int getDialog2IsEmpty() { return Sim::self().call("VehicleEvent","getDialog2IsEmpty",QVariantList{}).value<int>(); }
 Q_INVOKABLE QString getDialog2ListInfo(int a0) { return Sim::self().call("VehicleEvent","getDialog2ListInfo",QVariantList{QVariant::fromValue(a0)}).value<QString>(); }
 Q_INVOKABLE int getDialog2ListTotal() { return Sim::self().call("VehicleEvent","getDialog2ListTotal",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setDialog2ListState(int a0, int a1, int a2) { Sim::self().call("VehicleEvent","setDialog2ListState",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE int getVehicleSpeed() { return Sim::self().call("VehicleEvent","getVehicleSpeed",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTachoSpeed() { return Sim::self().call("VehicleEvent","getTachoSpeed",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setUnit(int a0, int a1) { Sim::self().call("VehicleEvent","setUnit",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setUnit2(int a0, int a1) { Sim::self().call("VehicleEvent","setUnit2",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setTripUnit(int a0) { Sim::self().call("VehicleEvent","setTripUnit",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setTime24h(int a0) { Sim::self().call("VehicleEvent","setTime24h",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setTempUnit(int a0) { Sim::self().call("VehicleEvent","setTempUnit",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setFuelUnit(int a0) { Sim::self().call("VehicleEvent","setFuelUnit",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getFollowUnit() { return Sim::self().call("VehicleEvent","getFollowUnit",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTripUnit() { return Sim::self().call("VehicleEvent","getTripUnit",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTime24h() { return Sim::self().call("VehicleEvent","getTime24h",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTempUnit() { return Sim::self().call("VehicleEvent","getTempUnit",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFuelUnit() { return Sim::self().call("VehicleEvent","getFuelUnit",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getPressureUnit() { return Sim::self().call("VehicleEvent","getPressureUnit",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setFuelParam(int a0, int a1) { Sim::self().call("VehicleEvent","setFuelParam",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setFuelFillerRightSide(int a0) { Sim::self().call("VehicleEvent","setFuelFillerRightSide",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setMainTankCap(int a0) { Sim::self().call("VehicleEvent","setMainTankCap",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setSubTankCap(int a0) { Sim::self().call("VehicleEvent","setSubTankCap",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getDte() { return Sim::self().call("VehicleEvent","getDte",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getNaviMileage() { return Sim::self().call("VehicleEvent","getNaviMileage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFuelPercentage() { return Sim::self().call("VehicleEvent","getFuelPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFuelFillerRight() { return Sim::self().call("VehicleEvent","getFuelFillerRight",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFuelState() { return Sim::self().call("VehicleEvent","getFuelState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFuelTank(int a0) { return Sim::self().call("VehicleEvent","getFuelTank",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getTankFuelPercetage(int a0) { return Sim::self().call("VehicleEvent","getTankFuelPercetage",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getTankFuelState(int a0) { return Sim::self().call("VehicleEvent","getTankFuelState",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setDashboardId(int a0) { Sim::self().call("VehicleEvent","setDashboardId",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getDashboardId() { return Sim::self().call("VehicleEvent","getDashboardId",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMenuId() { return Sim::self().call("VehicleEvent","getMenuId",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setTripParam(int a0, int a1) { Sim::self().call("VehicleEvent","setTripParam",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setOdo(int a0, int a1) { Sim::self().call("VehicleEvent","setOdo",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setTripMode(int a0) { Sim::self().call("VehicleEvent","setTripMode",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void resetTrip(int a0) { Sim::self().call("VehicleEvent","resetTrip",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getOdo() { return Sim::self().call("VehicleEvent","getOdo",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getTrip(int a0) { return Sim::self().call("VehicleEvent","getTrip",QVariantList{QVariant::fromValue(a0)}).value<float>(); }
 Q_INVOKABLE int getTripType() { return Sim::self().call("VehicleEvent","getTripType",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getAvgFuel() { return Sim::self().call("VehicleEvent","getAvgFuel",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getAvgSpeed() { return Sim::self().call("VehicleEvent","getAvgSpeed",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTravelTime() { return Sim::self().call("VehicleEvent","getTravelTime",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTpmsPressure(int a0) { return Sim::self().call("VehicleEvent","getTpmsPressure",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getTpmsState(int a0) { return Sim::self().call("VehicleEvent","getTpmsState",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getTpmsTemp(int a0) { return Sim::self().call("VehicleEvent","getTpmsTemp",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setTpmsReset() { Sim::self().call("VehicleEvent","setTpmsReset",QVariantList{}); }
 Q_INVOKABLE int getDoor(int a0) { return Sim::self().call("VehicleEvent","getDoor",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setSinceResetZero() { Sim::self().call("VehicleEvent","setSinceResetZero",QVariantList{}); }
 Q_INVOKABLE void setSinceStartZero() { Sim::self().call("VehicleEvent","setSinceStartZero",QVariantList{}); }
 Q_INVOKABLE float getSinceAvgFuel(int a0) { return Sim::self().call("VehicleEvent","getSinceAvgFuel",QVariantList{QVariant::fromValue(a0)}).value<float>(); }
 Q_INVOKABLE int getSinceAvgSpeed(int a0) { return Sim::self().call("VehicleEvent","getSinceAvgSpeed",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getSinceDte(int a0) { return Sim::self().call("VehicleEvent","getSinceDte",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getSinceTravelTime(int a0) { return Sim::self().call("VehicleEvent","getSinceTravelTime",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getSinceDrivingMileage(int a0) { return Sim::self().call("VehicleEvent","getSinceDrivingMileage",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setEcoSettings(int a0) { Sim::self().call("VehicleEvent","setEcoSettings",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getEcoShow() { return Sim::self().call("VehicleEvent","getEcoShow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getEcoEnabled() { return Sim::self().call("VehicleEvent","getEcoEnabled",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getEcoValue() { return Sim::self().call("VehicleEvent","getEcoValue",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getLpk() { return Sim::self().call("VehicleEvent","getLpk",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getLpkUnit() { return Sim::self().call("VehicleEvent","getLpkUnit",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setStartStopSettings(int a0) { Sim::self().call("VehicleEvent","setStartStopSettings",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getIStopTimeMode() { return Sim::self().call("VehicleEvent","getIStopTimeMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getIStopUseTime() { return Sim::self().call("VehicleEvent","getIStopUseTime",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getIStopStartSavingsFuel() { return Sim::self().call("VehicleEvent","getIStopStartSavingsFuel",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getIStopResetSavingsFuel() { return Sim::self().call("VehicleEvent","getIStopResetSavingsFuel",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getIStopStartTotalTime() { return Sim::self().call("VehicleEvent","getIStopStartTotalTime",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getIStopResetTotalTime() { return Sim::self().call("VehicleEvent","getIStopResetTotalTime",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseNotifyId() { return Sim::self().call("VehicleEvent","getCruiseNotifyId",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseState() { return Sim::self().call("VehicleEvent","getCruiseState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseSpeedSet() { return Sim::self().call("VehicleEvent","getCruiseSpeedSet",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseSpeedUnit() { return Sim::self().call("VehicleEvent","getCruiseSpeedUnit",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getLimSpeedState() { return Sim::self().call("VehicleEvent","getLimSpeedState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseSpeedState() { return Sim::self().call("VehicleEvent","getCruiseSpeedState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseDownHillSpeedState() { return Sim::self().call("VehicleEvent","getCruiseDownHillSpeedState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseSetSpeed() { return Sim::self().call("VehicleEvent","getCruiseSetSpeed",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseAccFollowDistance() { return Sim::self().call("VehicleEvent","getCruiseAccFollowDistance",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseAccFrontCarState() { return Sim::self().call("VehicleEvent","getCruiseAccFrontCarState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseAccDistanceColor() { return Sim::self().call("VehicleEvent","getCruiseAccDistanceColor",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseAccState() { return Sim::self().call("VehicleEvent","getCruiseAccState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseAccInterfaceState() { return Sim::self().call("VehicleEvent","getCruiseAccInterfaceState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseLimitSpeed() { return Sim::self().call("VehicleEvent","getCruiseLimitSpeed",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFcw() { return Sim::self().call("VehicleEvent","getFcw",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getFcwDuration() { return Sim::self().call("VehicleEvent","getFcwDuration",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getFcwSymbol() { return Sim::self().call("VehicleEvent","getFcwSymbol",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getWaterTempPercentage() { return Sim::self().call("VehicleEvent","getWaterTempPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getWaterTemp() { return Sim::self().call("VehicleEvent","getWaterTemp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getWaterTempState() { return Sim::self().call("VehicleEvent","getWaterTempState",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBright() { Sim::self().call("VehicleEvent","setBright",QVariantList{}); }
 Q_INVOKABLE int getBright() { return Sim::self().call("VehicleEvent","getBright",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBrightMode() { return Sim::self().call("VehicleEvent","getBrightMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBrightSetMode() { return Sim::self().call("VehicleEvent","getBrightSetMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBrightSetMode(int a0) { Sim::self().call("VehicleEvent","setBrightSetMode",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getLightBright() { return Sim::self().call("VehicleEvent","getLightBright",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setLightBright(int a0) { Sim::self().call("VehicleEvent","setLightBright",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getDarkBright() { return Sim::self().call("VehicleEvent","getDarkBright",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setDarkBright(int a0) { Sim::self().call("VehicleEvent","setDarkBright",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE QString getMcuDebugMsg() { return Sim::self().call("VehicleEvent","getMcuDebugMsg",QVariantList{}).value<QString>(); }
 Q_INVOKABLE int getScannerEnabled() { return Sim::self().call("VehicleEvent","getScannerEnabled",QVariantList{}).value<int>(); }
 Q_INVOKABLE QString getScannerMsg() { return Sim::self().call("VehicleEvent","getScannerMsg",QVariantList{}).value<QString>(); }
 Q_INVOKABLE int getSwcState() { return Sim::self().call("VehicleEvent","getSwcState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getSwcKey() { return Sim::self().call("VehicleEvent","getSwcKey",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRadarFrontDistance(int a0) { return Sim::self().call("VehicleEvent","getRadarFrontDistance",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getRadarFrontState(int a0) { return Sim::self().call("VehicleEvent","getRadarFrontState",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getRadarRearDistance(int a0) { return Sim::self().call("VehicleEvent","getRadarRearDistance",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getRadarRearState(int a0) { return Sim::self().call("VehicleEvent","getRadarRearState",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getRadarShow() { return Sim::self().call("VehicleEvent","getRadarShow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTrackAngel() { return Sim::self().call("VehicleEvent","getTrackAngel",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRoll() { return Sim::self().call("VehicleEvent","getRoll",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getPitch() { return Sim::self().call("VehicleEvent","getPitch",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGforeX() { return Sim::self().call("VehicleEvent","getGforeX",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGforeY() { return Sim::self().call("VehicleEvent","getGforeY",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGforeZ() { return Sim::self().call("VehicleEvent","getGforeZ",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getPressure() { return Sim::self().call("VehicleEvent","getPressure",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getAltitude() { return Sim::self().call("VehicleEvent","getAltitude",QVariantList{}).value<float>(); }
 Q_INVOKABLE QString getVersion() { return Sim::self().call("VehicleEvent","getVersion",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getVIN() { return Sim::self().call("VehicleEvent","getVIN",QVariantList{}).value<QString>(); }
 Q_INVOKABLE void setRtc(QString a0) { Sim::self().call("VehicleEvent","setRtc",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE QString getRtc() { return Sim::self().call("VehicleEvent","getRtc",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getGear() { return Sim::self().call("VehicleEvent","getGear",QVariantList{}).value<QString>(); }
 Q_INVOKABLE int getGearIndex() { return Sim::self().call("VehicleEvent","getGearIndex",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGearNum() { return Sim::self().call("VehicleEvent","getGearNum",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getReverseGear() { return Sim::self().call("VehicleEvent","getReverseGear",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFlickerGear() { return Sim::self().call("VehicleEvent","getFlickerGear",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getShowGear() { return Sim::self().call("VehicleEvent","getShowGear",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getManualGear() { return Sim::self().call("VehicleEvent","getManualGear",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAutoGear() { return Sim::self().call("VehicleEvent","getAutoGear",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHas4WD() { return Sim::self().call("VehicleEvent","getHas4WD",QVariantList{}).value<int>(); }
 Q_INVOKABLE int get4WDGear() { return Sim::self().call("VehicleEvent","get4WDGear",QVariantList{}).value<int>(); }
 Q_INVOKABLE int get4WDFlicker() { return Sim::self().call("VehicleEvent","get4WDFlicker",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBrakePedalPostion() { return Sim::self().call("VehicleEvent","getBrakePedalPostion",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAcc() { return Sim::self().call("VehicleEvent","getAcc",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getColdIap() { return Sim::self().call("VehicleEvent","getColdIap",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getSplashEnd() { return Sim::self().call("VehicleEvent","getSplashEnd",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTurnLeftLight() { return Sim::self().call("VehicleEvent","getTurnLeftLight",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTurnRightLight() { return Sim::self().call("VehicleEvent","getTurnRightLight",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTurnLeftLightEnabled() { return Sim::self().call("VehicleEvent","getTurnLeftLightEnabled",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTurnRightLightEnabled() { return Sim::self().call("VehicleEvent","getTurnRightLightEnabled",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setHudItem(int a0, int a1) { Sim::self().call("VehicleEvent","setHudItem",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setHudOtaPercentage(int a0) { Sim::self().call("VehicleEvent","setHudOtaPercentage",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getHudDevice() { return Sim::self().call("VehicleEvent","getHudDevice",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudItem(int a0) { return Sim::self().call("VehicleEvent","getHudItem",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getHudSetup(int a0) { return Sim::self().call("VehicleEvent","getHudSetup",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getAudiOilRange() { return Sim::self().call("VehicleEvent","getAudiOilRange",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAudiOilDays() { return Sim::self().call("VehicleEvent","getAudiOilDays",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAudiCheckRange() { return Sim::self().call("VehicleEvent","getAudiCheckRange",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAudiCheckDays() { return Sim::self().call("VehicleEvent","getAudiCheckDays",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAudiMaintentType() { return Sim::self().call("VehicleEvent","getAudiMaintentType",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAudiMaintentTripUnit() { return Sim::self().call("VehicleEvent","getAudiMaintentTripUnit",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setMainTainItem(int a0, int a1) { Sim::self().call("VehicleEvent","setMainTainItem",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setMainTainState(int a0, int a1) { Sim::self().call("VehicleEvent","setMainTainState",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setMainTainMileage(int a0, int a1) { Sim::self().call("VehicleEvent","setMainTainMileage",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setMainTainDate(int a0, QString a1) { Sim::self().call("VehicleEvent","setMainTainDate",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setMainTainId(int a0) { Sim::self().call("VehicleEvent","setMainTainId",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getMainTainState(int a0) { return Sim::self().call("VehicleEvent","getMainTainState",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getMainTainId() { return Sim::self().call("VehicleEvent","getMainTainId",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMainTainItem() { return Sim::self().call("VehicleEvent","getMainTainItem",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMainTainMileage(int a0) { return Sim::self().call("VehicleEvent","getMainTainMileage",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE QString getMainTainDate(int a0) { return Sim::self().call("VehicleEvent","getMainTainDate",QVariantList{QVariant::fromValue(a0)}).value<QString>(); }
 Q_INVOKABLE int getMainTainYear(int a0) { return Sim::self().call("VehicleEvent","getMainTainYear",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getMainTainMonth(int a0) { return Sim::self().call("VehicleEvent","getMainTainMonth",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getMainTainDay(int a0) { return Sim::self().call("VehicleEvent","getMainTainDay",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getMainTainReminder(int a0) { return Sim::self().call("VehicleEvent","getMainTainReminder",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getMainTainDuration() { return Sim::self().call("VehicleEvent","getMainTainDuration",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMaintentMileage() { return Sim::self().call("VehicleEvent","getMaintentMileage",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setOverSpeedWarning(int a0, int a1) { Sim::self().call("VehicleEvent","setOverSpeedWarning",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE int getOverSpeedWarningEnabled() { return Sim::self().call("VehicleEvent","getOverSpeedWarningEnabled",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOverSpeedWarningShow() { return Sim::self().call("VehicleEvent","getOverSpeedWarningShow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOverSpeedWarningSpeed() { return Sim::self().call("VehicleEvent","getOverSpeedWarningSpeed",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setSystemParam(int a0, int a1) { Sim::self().call("VehicleEvent","setSystemParam",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setSteeringLearning(int a0, int a1, int a2, int a3, int a4, int a5) { Sim::self().call("VehicleEvent","setSteeringLearning",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2),QVariant::fromValue(a3),QVariant::fromValue(a4),QVariant::fromValue(a5)}); }
 Q_INVOKABLE void setNotify(ushort a0, ushort a1, ushort a2, ushort a3, ushort a4, ushort a5, ushort a6, ushort a7, ushort a8, ushort a9) { Sim::self().call("VehicleEvent","setNotify",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2),QVariant::fromValue(a3),QVariant::fromValue(a4),QVariant::fromValue(a5),QVariant::fromValue(a6),QVariant::fromValue(a7),QVariant::fromValue(a8),QVariant::fromValue(a9)}); }
 Q_INVOKABLE int getOilPressure() { return Sim::self().call("VehicleEvent","getOilPressure",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOilPressureState() { return Sim::self().call("VehicleEvent","getOilPressureState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOilTempPercentage() { return Sim::self().call("VehicleEvent","getOilTempPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGearBoxTemp() { return Sim::self().call("VehicleEvent","getGearBoxTemp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGearBoxTempPercentage() { return Sim::self().call("VehicleEvent","getGearBoxTempPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOilTemp() { return Sim::self().call("VehicleEvent","getOilTemp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOilTempState() { return Sim::self().call("VehicleEvent","getOilTempState",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getBatteryVoltage() { return Sim::self().call("VehicleEvent","getBatteryVoltage",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getTransmissionTemp() { return Sim::self().call("VehicleEvent","getTransmissionTemp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTransmissionTempPercentage() { return Sim::self().call("VehicleEvent","getTransmissionTempPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getOutSideTemp() { return Sim::self().call("VehicleEvent","getOutSideTemp",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getDiffOilTemp() { return Sim::self().call("VehicleEvent","getDiffOilTemp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOilLifePercentage() { return Sim::self().call("VehicleEvent","getOilLifePercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRemainingFuelFilter() { return Sim::self().call("VehicleEvent","getRemainingFuelFilter",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTurbo() { return Sim::self().call("VehicleEvent","getTurbo",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBoostPercentage() { return Sim::self().call("VehicleEvent","getBoostPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordMyKeyDistanceState() { return Sim::self().call("VehicleEvent","getFordMyKeyDistanceState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordMyKeyType() { return Sim::self().call("VehicleEvent","getFordMyKeyType",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordMyKeyNums() { return Sim::self().call("VehicleEvent","getFordMyKeyNums",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordMyKeyKeys() { return Sim::self().call("VehicleEvent","getFordMyKeyKeys",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordMyKeyDistance() { return Sim::self().call("VehicleEvent","getFordMyKeyDistance",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordMyKeyDialogState() { return Sim::self().call("VehicleEvent","getFordMyKeyDialogState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordMyKeyDialogText() { return Sim::self().call("VehicleEvent","getFordMyKeyDialogText",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setTrackAppsSetup(int a0, int a1, int a2) { Sim::self().call("VehicleEvent","setTrackAppsSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE int getMustangTrackAppShow() { return Sim::self().call("VehicleEvent","getMustangTrackAppShow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMustangTrackAppText() { return Sim::self().call("VehicleEvent","getMustangTrackAppText",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMustangTrackAppAction() { return Sim::self().call("VehicleEvent","getMustangTrackAppAction",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMustangTrackAppStep() { return Sim::self().call("VehicleEvent","getMustangTrackAppStep",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMustangTrackAppCountdown() { return Sim::self().call("VehicleEvent","getMustangTrackAppCountdown",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMustangTrackAppPercentage() { return Sim::self().call("VehicleEvent","getMustangTrackAppPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getMustangTrackAppDuration() { return Sim::self().call("VehicleEvent","getMustangTrackAppDuration",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getMustangTrackAppSpeed() { return Sim::self().call("VehicleEvent","getMustangTrackAppSpeed",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMustangTrackAppDistance() { return Sim::self().call("VehicleEvent","getMustangTrackAppDistance",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getMustangTrackAppForce() { return Sim::self().call("VehicleEvent","getMustangTrackAppForce",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getAirFuelRatio() { return Sim::self().call("VehicleEvent","getAirFuelRatio",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getCylinderHeadTemp() { return Sim::self().call("VehicleEvent","getCylinderHeadTemp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getVacuumBoost() { return Sim::self().call("VehicleEvent","getVacuumBoost",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getVacuumBoostDir() { return Sim::self().call("VehicleEvent","getVacuumBoostDir",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getVacuumBoostPercentage() { return Sim::self().call("VehicleEvent","getVacuumBoostPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getInletAirTemp() { return Sim::self().call("VehicleEvent","getInletAirTemp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getInletAirTempPercentage() { return Sim::self().call("VehicleEvent","getInletAirTempPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordPitch() { return Sim::self().call("VehicleEvent","getFordPitch",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordRoll() { return Sim::self().call("VehicleEvent","getFordRoll",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordStartStopText() { return Sim::self().call("VehicleEvent","getFordStartStopText",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordTorque(int a0) { return Sim::self().call("VehicleEvent","getFordTorque",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getMustangSetupInfo(int a0, int a1, int a2) { return Sim::self().call("VehicleEvent","getMustangSetupInfo",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}).value<int>(); }
 Q_INVOKABLE int getMustangAmbientLightState() { return Sim::self().call("VehicleEvent","getMustangAmbientLightState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMustangAmbientLightBright() { return Sim::self().call("VehicleEvent","getMustangAmbientLightBright",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMustangAmbientLightColor() { return Sim::self().call("VehicleEvent","getMustangAmbientLightColor",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMustangAmbientLightCustomR(int a0) { return Sim::self().call("VehicleEvent","getMustangAmbientLightCustomR",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getMustangAmbientLightCustomG(int a0) { return Sim::self().call("VehicleEvent","getMustangAmbientLightCustomG",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getMustangAmbientLightCustomB(int a0) { return Sim::self().call("VehicleEvent","getMustangAmbientLightCustomB",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setMPH(int a0) { Sim::self().call("VehicleEvent","setMPH",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setVehicleColor(int a0) { Sim::self().call("VehicleEvent","setVehicleColor",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setMcuReset() { Sim::self().call("VehicleEvent","setMcuReset",QVariantList{}); }
 Q_INVOKABLE void setLineTracking(int a0) { Sim::self().call("VehicleEvent","setLineTracking",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setReverseAlarm(int a0) { Sim::self().call("VehicleEvent","setReverseAlarm",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setVehicleModel(int a0) { Sim::self().call("VehicleEvent","setVehicleModel",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setArmReset() { Sim::self().call("VehicleEvent","setArmReset",QVariantList{}); }
 Q_INVOKABLE void setAmbientLightDetection(int a0) { Sim::self().call("VehicleEvent","setAmbientLightDetection",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setFuelType(int a0) { Sim::self().call("VehicleEvent","setFuelType",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getMph() { return Sim::self().call("VehicleEvent","getMph",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getVehicleModel() { return Sim::self().call("VehicleEvent","getVehicleModel",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getLineTracking() { return Sim::self().call("VehicleEvent","getLineTracking",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getReverseAlarm() { return Sim::self().call("VehicleEvent","getReverseAlarm",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getVehicleColor() { return Sim::self().call("VehicleEvent","getVehicleColor",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getInSideTemp() { return Sim::self().call("VehicleEvent","getInSideTemp",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getOilDepthPercentage() { return Sim::self().call("VehicleEvent","getOilDepthPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudMVisionOff() { return Sim::self().call("VehicleEvent","getHudMVisionOff",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudDriverAssistOff() { return Sim::self().call("VehicleEvent","getHudDriverAssistOff",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudNaviOff() { return Sim::self().call("VehicleEvent","getHudNaviOff",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudCtrlMsgOff() { return Sim::self().call("VehicleEvent","getHudCtrlMsgOff",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudTurnLightOff() { return Sim::self().call("VehicleEvent","getHudTurnLightOff",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudTurnLeft() { return Sim::self().call("VehicleEvent","getHudTurnLeft",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudTurnRight() { return Sim::self().call("VehicleEvent","getHudTurnRight",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudSpeedUnit() { return Sim::self().call("VehicleEvent","getHudSpeedUnit",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudSpeedUnitOff() { return Sim::self().call("VehicleEvent","getHudSpeedUnitOff",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudSpeedColor() { return Sim::self().call("VehicleEvent","getHudSpeedColor",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHudLangId() { return Sim::self().call("VehicleEvent","getHudLangId",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCrawlLevel() { return Sim::self().call("VehicleEvent","getCrawlLevel",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBsmOnOff() { return Sim::self().call("VehicleEvent","getBsmOnOff",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBsmSensitivity() { return Sim::self().call("VehicleEvent","getBsmSensitivity",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBsmBright() { return Sim::self().call("VehicleEvent","getBsmBright",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBsmRcta() { return Sim::self().call("VehicleEvent","getBsmRcta",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBsmSettings(int a0) { Sim::self().call("VehicleEvent","setBsmSettings",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getPcsOnOff() { return Sim::self().call("VehicleEvent","getPcsOnOff",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getPcsSensitivity() { return Sim::self().call("VehicleEvent","getPcsSensitivity",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setPcsSettings(int a0) { Sim::self().call("VehicleEvent","setPcsSettings",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getRoadMode() { return Sim::self().call("VehicleEvent","getRoadMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getDriverMode() { return Sim::self().call("VehicleEvent","getDriverMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCompass() { return Sim::self().call("VehicleEvent","getCompass",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getDriverModeAnimationState() { return Sim::self().call("VehicleEvent","getDriverModeAnimationState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getSteeringMode() { return Sim::self().call("VehicleEvent","getSteeringMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAwdState(int a0) { return Sim::self().call("VehicleEvent","getAwdState",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getPbdSystem() { return Sim::self().call("VehicleEvent","getPbdSystem",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getPbdKicksersor() { return Sim::self().call("VehicleEvent","getPbdKicksersor",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getPbdVolume() { return Sim::self().call("VehicleEvent","getPbdVolume",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getPbdAngle() { return Sim::self().call("VehicleEvent","getPbdAngle",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setDomeLightSettings(int a0) { Sim::self().call("VehicleEvent","setDomeLightSettings",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getRearBright() { return Sim::self().call("VehicleEvent","getRearBright",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearLight() { return Sim::self().call("VehicleEvent","getRearLight",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearLightColor() { return Sim::self().call("VehicleEvent","getRearLightColor",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearBuzzerTone() { return Sim::self().call("VehicleEvent","getRearBuzzerTone",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearBuzzerVolume() { return Sim::self().call("VehicleEvent","getRearBuzzerVolume",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearLeftMidWindow() { return Sim::self().call("VehicleEvent","getRearLeftMidWindow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearLeftWindow() { return Sim::self().call("VehicleEvent","getRearLeftWindow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearRightMidWindow() { return Sim::self().call("VehicleEvent","getRearRightMidWindow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearRightWindow() { return Sim::self().call("VehicleEvent","getRearRightWindow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearHvacFan() { return Sim::self().call("VehicleEvent","getRearHvacFan",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearHvacAuto() { return Sim::self().call("VehicleEvent","getRearHvacAuto",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearHvacMode() { return Sim::self().call("VehicleEvent","getRearHvacMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRearHvacAc() { return Sim::self().call("VehicleEvent","getRearHvacAc",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getRearHvacTemp() { return Sim::self().call("VehicleEvent","getRearHvacTemp",QVariantList{}).value<float>(); }
 Q_INVOKABLE void setDrivingAssistSettings(int a0) { Sim::self().call("VehicleEvent","setDrivingAssistSettings",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getRcta() { return Sim::self().call("VehicleEvent","getRcta",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRctaVolume() { return Sim::self().call("VehicleEvent","getRctaVolume",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTmn() { return Sim::self().call("VehicleEvent","getTmn",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTmnDistance() { return Sim::self().call("VehicleEvent","getTmnDistance",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getParkingAssist() { return Sim::self().call("VehicleEvent","getParkingAssist",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getNanoe() { return Sim::self().call("VehicleEvent","getNanoe",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getIcs() { return Sim::self().call("VehicleEvent","getIcs",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getChassisLiftState() { return Sim::self().call("VehicleEvent","getChassisLiftState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getChassisLiftUp() { return Sim::self().call("VehicleEvent","getChassisLiftUp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getChassisLiftDown() { return Sim::self().call("VehicleEvent","getChassisLiftDown",QVariantList{}).value<int>(); }
 Q_INVOKABLE bool getChassisLiftDoing() { return Sim::self().call("VehicleEvent","getChassisLiftDoing",QVariantList{}).value<bool>(); }
 Q_INVOKABLE int getChassisEnable() { return Sim::self().call("VehicleEvent","getChassisEnable",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getChassisChecked(int a0) { return Sim::self().call("VehicleEvent","getChassisChecked",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getChassisSelect(int a0) { return Sim::self().call("VehicleEvent","getChassisSelect",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setLDA(int a0) { Sim::self().call("VehicleEvent","setLDA",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setSteerAssist() { Sim::self().call("VehicleEvent","setSteerAssist",QVariantList{}); }
 Q_INVOKABLE void setAlarmSensitivity() { Sim::self().call("VehicleEvent","setAlarmSensitivity",QVariantList{}); }
 Q_INVOKABLE void setShakeDetection() { Sim::self().call("VehicleEvent","setShakeDetection",QVariantList{}); }
 Q_INVOKABLE void setShakeSensitivity() { Sim::self().call("VehicleEvent","setShakeSensitivity",QVariantList{}); }
 Q_INVOKABLE void setLaneCenterTrack() { Sim::self().call("VehicleEvent","setLaneCenterTrack",QVariantList{}); }
 Q_INVOKABLE void setLdaAlarmType() { Sim::self().call("VehicleEvent","setLdaAlarmType",QVariantList{}); }
 Q_INVOKABLE int getRightLaneState() { return Sim::self().call("VehicleEvent","getRightLaneState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getLeftLaneState() { return Sim::self().call("VehicleEvent","getLeftLaneState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRightLaneFlicker() { return Sim::self().call("VehicleEvent","getRightLaneFlicker",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getLeftLaneFlicker() { return Sim::self().call("VehicleEvent","getLeftLaneFlicker",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getVehiclePosition() { return Sim::self().call("VehicleEvent","getVehiclePosition",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getVehicleFlicker() { return Sim::self().call("VehicleEvent","getVehicleFlicker",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getSteerAssist() { return Sim::self().call("VehicleEvent","getSteerAssist",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAlarmSensitivity() { return Sim::self().call("VehicleEvent","getAlarmSensitivity",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getShakeDetection() { return Sim::self().call("VehicleEvent","getShakeDetection",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getShakeSensitivity() { return Sim::self().call("VehicleEvent","getShakeSensitivity",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAlarmType() { return Sim::self().call("VehicleEvent","getAlarmType",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getLaneCenterTrack() { return Sim::self().call("VehicleEvent","getLaneCenterTrack",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRightArrow() { return Sim::self().call("VehicleEvent","getRightArrow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getLeftArrow() { return Sim::self().call("VehicleEvent","getLeftArrow",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenz(int a0, int a1, int a2) { Sim::self().call("VehicleEvent","setBenz",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE void setBenzLightingDelay(int a0) { Sim::self().call("VehicleEvent","setBenzLightingDelay",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzLightingDelay() { return Sim::self().call("VehicleEvent","getBenzLightingDelay",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzSurroundLighting(int a0) { Sim::self().call("VehicleEvent","setBenzSurroundLighting",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzSurroundLighting() { return Sim::self().call("VehicleEvent","getBenzSurroundLighting",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzDoorAutoLock(int a0) { Sim::self().call("VehicleEvent","setBenzDoorAutoLock",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzDoorAutoLock() { return Sim::self().call("VehicleEvent","getBenzDoorAutoLock",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzDoorLockSound(int a0) { Sim::self().call("VehicleEvent","setBenzDoorLockSound",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzDoorLockSound() { return Sim::self().call("VehicleEvent","getBenzDoorLockSound",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzRainfallSensorSensitivity(int a0) { Sim::self().call("VehicleEvent","setBenzRainfallSensorSensitivity",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzRainfallSensorSensitivity() { return Sim::self().call("VehicleEvent","getBenzRainfallSensorSensitivity",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzSpeedLimited(int a0) { Sim::self().call("VehicleEvent","setBenzSpeedLimited",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzSpeedLimited() { return Sim::self().call("VehicleEvent","getBenzSpeedLimited",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzE260lSetup(int a0, int a1) { Sim::self().call("VehicleEvent","setBenzE260lSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE int getBenzE260lSetup(int a0) { return Sim::self().call("VehicleEvent","getBenzE260lSetup",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setBenzAllSetup(int a0, int a1) { Sim::self().call("VehicleEvent","setBenzAllSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE int getBenzAllSetup(int a0) { return Sim::self().call("VehicleEvent","getBenzAllSetup",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getJeepHillStartAssist() { return Sim::self().call("VehicleEvent","getJeepHillStartAssist",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getJeepHeadLampsWithWipers() { return Sim::self().call("VehicleEvent","getJeepHeadLampsWithWipers",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getJeepRemoteUnlockSequence() { return Sim::self().call("VehicleEvent","getJeepRemoteUnlockSequence",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getJeepAutoUnlockOnExit() { return Sim::self().call("VehicleEvent","getJeepAutoUnlockOnExit",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getJeepFlashLampWithLock() { return Sim::self().call("VehicleEvent","getJeepFlashLampWithLock",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getJeepIlluminApproach() { return Sim::self().call("VehicleEvent","getJeepIlluminApproach",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getJeepKeyOffPowerDelay() { return Sim::self().call("VehicleEvent","getJeepKeyOffPowerDelay",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getJeepLampOffDelay() { return Sim::self().call("VehicleEvent","getJeepLampOffDelay",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getXciNotifyState(int a0) { return Sim::self().call("VehicleEvent","getXciNotifyState",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getNissanSetupInfo(int a0) { return Sim::self().call("VehicleEvent","getNissanSetupInfo",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getNissanFocus() { return Sim::self().call("VehicleEvent","getNissanFocus",QVariantList{}).value<int>(); }
 Q_INVOKABLE QString getNaviTitle() { return Sim::self().call("VehicleEvent","getNaviTitle",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getNaviDirection() { return Sim::self().call("VehicleEvent","getNaviDirection",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getNaviInfo() { return Sim::self().call("VehicleEvent","getNaviInfo",QVariantList{}).value<QString>(); }
 Q_INVOKABLE void setOilLifeReset() { Sim::self().call("VehicleEvent","setOilLifeReset",QVariantList{}); }
 Q_INVOKABLE void setOilLifeReset2() { Sim::self().call("VehicleEvent","setOilLifeReset2",QVariantList{}); }
 Q_INVOKABLE void mediaSourceInquire(int a0) { Sim::self().call("VehicleEvent","mediaSourceInquire",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setMediaSource(int a0) { Sim::self().call("VehicleEvent","setMediaSource",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getMediaCurrentShow() { return Sim::self().call("VehicleEvent","getMediaCurrentShow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMediaCurrentSource() { return Sim::self().call("VehicleEvent","getMediaCurrentSource",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMediaCurrentType() { return Sim::self().call("VehicleEvent","getMediaCurrentType",QVariantList{}).value<int>(); }
 Q_INVOKABLE QString getMediaCurrentTitle() { return Sim::self().call("VehicleEvent","getMediaCurrentTitle",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getMediaCurrentInfo() { return Sim::self().call("VehicleEvent","getMediaCurrentInfo",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getMediaCurrentInfo2() { return Sim::self().call("VehicleEvent","getMediaCurrentInfo2",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getMediaCurrentInfo3() { return Sim::self().call("VehicleEvent","getMediaCurrentInfo3",QVariantList{}).value<QString>(); }
 Q_INVOKABLE int getMediaSource() { return Sim::self().call("VehicleEvent","getMediaSource",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMediaListShow() { return Sim::self().call("VehicleEvent","getMediaListShow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMediaListPlayingIndex() { return Sim::self().call("VehicleEvent","getMediaListPlayingIndex",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMediaListCursorIndex() { return Sim::self().call("VehicleEvent","getMediaListCursorIndex",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMediaListScrollback() { return Sim::self().call("VehicleEvent","getMediaListScrollback",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMediaListTrackTotal() { return Sim::self().call("VehicleEvent","getMediaListTrackTotal",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMediaListTrackCurrent() { return Sim::self().call("VehicleEvent","getMediaListTrackCurrent",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMediaListWinShowMax() { return Sim::self().call("VehicleEvent","getMediaListWinShowMax",QVariantList{}).value<int>(); }
 Q_INVOKABLE QString getMediaItems() { return Sim::self().call("VehicleEvent","getMediaItems",QVariantList{}).value<QString>(); }
 Q_INVOKABLE int getKersDynamic() { return Sim::self().call("VehicleEvent","getKersDynamic",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getKersChargePower() { return Sim::self().call("VehicleEvent","getKersChargePower",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getKersEcoMileage() { return Sim::self().call("VehicleEvent","getKersEcoMileage",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getKersBatteryPower() { return Sim::self().call("VehicleEvent","getKersBatteryPower",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getKersBatteryMile() { return Sim::self().call("VehicleEvent","getKersBatteryMile",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAdblueEnabled() { return Sim::self().call("VehicleEvent","getAdblueEnabled",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAdblueColor() { return Sim::self().call("VehicleEvent","getAdblueColor",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAdblueMileage() { return Sim::self().call("VehicleEvent","getAdblueMileage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getPwsShow() { return Sim::self().call("VehicleEvent","getPwsShow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getPwsTarget(int a0) { return Sim::self().call("VehicleEvent","getPwsTarget",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getDpcFrontLevel(int a0) { return Sim::self().call("VehicleEvent","getDpcFrontLevel",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getDpcRearLevel(int a0) { return Sim::self().call("VehicleEvent","getDpcRearLevel",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getFordTrailerSwayControl() { return Sim::self().call("VehicleEvent","getFordTrailerSwayControl",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordTrailerStatus(int a0) { return Sim::self().call("VehicleEvent","getFordTrailerStatus",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getFordTrailerCurrentId() { return Sim::self().call("VehicleEvent","getFordTrailerCurrentId",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordTrailerBrakeMode() { return Sim::self().call("VehicleEvent","getFordTrailerBrakeMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordTrailerBrakeEffort() { return Sim::self().call("VehicleEvent","getFordTrailerBrakeEffort",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordTrailerHookType() { return Sim::self().call("VehicleEvent","getFordTrailerHookType",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordTrailerLength() { return Sim::self().call("VehicleEvent","getFordTrailerLength",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordTrailerMeasurement(int a0) { return Sim::self().call("VehicleEvent","getFordTrailerMeasurement",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getFordTrailerKeepSave() { return Sim::self().call("VehicleEvent","getFordTrailerKeepSave",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTrucksTrailerDistance() { return Sim::self().call("VehicleEvent","getTrucksTrailerDistance",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getTrucksTrailerGain() { return Sim::self().call("VehicleEvent","getTrucksTrailerGain",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getTrucksTrailerOilLifePercentage() { return Sim::self().call("VehicleEvent","getTrucksTrailerOilLifePercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTrucksTrailerOilLifeTrip() { return Sim::self().call("VehicleEvent","getTrucksTrailerOilLifeTrip",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTrucksTrailerFrontRadarState() { return Sim::self().call("VehicleEvent","getTrucksTrailerFrontRadarState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTrucksTrailerRrearRadarState() { return Sim::self().call("VehicleEvent","getTrucksTrailerRrearRadarState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTrucksTrailerOilPressure() { return Sim::self().call("VehicleEvent","getTrucksTrailerOilPressure",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTrucksTrailerBrakeState() { return Sim::self().call("VehicleEvent","getTrucksTrailerBrakeState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTrucksTrailerOutputState() { return Sim::self().call("VehicleEvent","getTrucksTrailerOutputState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTrucksTrailerOutput() { return Sim::self().call("VehicleEvent","getTrucksTrailerOutput",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTrucksShiftState() { return Sim::self().call("VehicleEvent","getTrucksShiftState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTrucksShiftGear() { return Sim::self().call("VehicleEvent","getTrucksShiftGear",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setTruckSetup(int a0, int a1) { Sim::self().call("VehicleEvent","setTruckSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setSeniorTruckSetup(int a0, int a1, int a2, int a3) { Sim::self().call("VehicleEvent","setSeniorTruckSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2),QVariant::fromValue(a3)}); }
 Q_INVOKABLE void setMustangAmbientLight(int a0, int a1) { Sim::self().call("VehicleEvent","setMustangAmbientLight",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setMustangSetup(int a0, int a1, int a2, int a3) { Sim::self().call("VehicleEvent","setMustangSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2),QVariant::fromValue(a3)}); }
 Q_INVOKABLE void setNissanDriverAssistSettings(int a0, int a1) { Sim::self().call("VehicleEvent","setNissanDriverAssistSettings",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setNissanVehicleSettings(int a0, int a1) { Sim::self().call("VehicleEvent","setNissanVehicleSettings",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE int getTruckSetup(int a0) { return Sim::self().call("VehicleEvent","getTruckSetup",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setToyotaSetup(int a0, int a1) { Sim::self().call("VehicleEvent","setToyotaSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setFiatSetup(int a0, int a1) { Sim::self().call("VehicleEvent","setFiatSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE int getFiatSetup(int a0) { return Sim::self().call("VehicleEvent","getFiatSetup",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getOffRoadDiffLock() { return Sim::self().call("VehicleEvent","getOffRoadDiffLock",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOffRoadESP() { return Sim::self().call("VehicleEvent","getOffRoadESP",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOffRoadHDC() { return Sim::self().call("VehicleEvent","getOffRoadHDC",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOffRoadMode() { return Sim::self().call("VehicleEvent","getOffRoadMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOffRoadCamera() { return Sim::self().call("VehicleEvent","getOffRoadCamera",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordReptorHdc() { return Sim::self().call("VehicleEvent","getFordReptorHdc",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordReptorEsc() { return Sim::self().call("VehicleEvent","getFordReptorEsc",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordReptorDrivingMode() { return Sim::self().call("VehicleEvent","getFordReptorDrivingMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordReptorSteeringMode() { return Sim::self().call("VehicleEvent","getFordReptorSteeringMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordDefStatus() { return Sim::self().call("VehicleEvent","getFordDefStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordDefSpeed() { return Sim::self().call("VehicleEvent","getFordDefSpeed",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getFordDefTrip() { return Sim::self().call("VehicleEvent","getFordDefTrip",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setFordTrailerSetup(int a0, int a1, int a2) { Sim::self().call("VehicleEvent","setFordTrailerSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE void setFordSetup(int a0, int a1, int a2) { Sim::self().call("VehicleEvent","setFordSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE int getFordSetup(int a0) { return Sim::self().call("VehicleEvent","getFordSetup",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setBmwSetup(int a0, int a1) { Sim::self().call("VehicleEvent","setBmwSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setBmwHomeLight(int a0) { Sim::self().call("VehicleEvent","setBmwHomeLight",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBmwHomeLight() { return Sim::self().call("VehicleEvent","getBmwHomeLight",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBmwTurnLight3Times(int a0) { Sim::self().call("VehicleEvent","setBmwTurnLight3Times",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBmwTurnLight3Times() { return Sim::self().call("VehicleEvent","getBmwTurnLight3Times",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBmwDrl(int a0) { Sim::self().call("VehicleEvent","setBmwDrl",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBmwDrl() { return Sim::self().call("VehicleEvent","getBmwDrl",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBmwDoorUnlock(int a0) { Sim::self().call("VehicleEvent","setBmwDoorUnlock",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBmwDoorUnlock() { return Sim::self().call("VehicleEvent","getBmwDoorUnlock",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBmwAutomaticSeatSdjustment(int a0) { Sim::self().call("VehicleEvent","setBmwAutomaticSeatSdjustment",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBmwAutomaticSeatAdjustment() { return Sim::self().call("VehicleEvent","getBmwAutomaticSeatAdjustment",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBmwAutomaticReLock(int a0) { Sim::self().call("VehicleEvent","setBmwAutomaticReLock",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBmwAutomaticReLock() { return Sim::self().call("VehicleEvent","getBmwAutomaticReLock",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBmwInterlockingAfterDriving(int a0) { Sim::self().call("VehicleEvent","setBmwInterlockingAfterDriving",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBmwInterlockingAfterDriving() { return Sim::self().call("VehicleEvent","getBmwInterlockingAfterDriving",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBmwFlashingWhenLock(int a0) { Sim::self().call("VehicleEvent","setBmwFlashingWhenLock",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBmwFlashingWhenLock() { return Sim::self().call("VehicleEvent","getBmwFlashingWhenLock",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBmwFlashingWhenUnLock(int a0) { Sim::self().call("VehicleEvent","setBmwFlashingWhenUnLock",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBmwFlashingWhenUnLock() { return Sim::self().call("VehicleEvent","getBmwFlashingWhenUnLock",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBmwTpmsInitial(int a0) { Sim::self().call("VehicleEvent","setBmwTpmsInitial",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setBmwLampBrightness(int a0) { Sim::self().call("VehicleEvent","setBmwLampBrightness",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBmwLampBrightness() { return Sim::self().call("VehicleEvent","getBmwLampBrightness",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBmwAutomaticWipers(int a0) { Sim::self().call("VehicleEvent","setBmwAutomaticWipers",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBmwAutomaticWipers() { return Sim::self().call("VehicleEvent","getBmwAutomaticWipers",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBmwMDonglixiangying() { return Sim::self().call("VehicleEvent","getBmwMDonglixiangying",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBmwMXuanguaxiangying() { return Sim::self().call("VehicleEvent","getBmwMXuanguaxiangying",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBmwMZhuanxiangxiangying() { return Sim::self().call("VehicleEvent","getBmwMZhuanxiangxiangying",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBmwMHuandangchengxu() { return Sim::self().call("VehicleEvent","getBmwMHuandangchengxu",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBmwMJiashimoshiqiehuan() { return Sim::self().call("VehicleEvent","getBmwMJiashimoshiqiehuan",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOilPercentage() { return Sim::self().call("VehicleEvent","getOilPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOilStr() { return Sim::self().call("VehicleEvent","getOilStr",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzDipanMode(int a0) { Sim::self().call("VehicleEvent","setBenzDipanMode",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzDipanMode() { return Sim::self().call("VehicleEvent","getBenzDipanMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzEspSwitch(int a0) { Sim::self().call("VehicleEvent","setBenzEspSwitch",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzEspSwitch() { return Sim::self().call("VehicleEvent","getBenzEspSwitch",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzRadarSwitch(int a0) { Sim::self().call("VehicleEvent","setBenzRadarSwitch",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzRadarSwitch() { return Sim::self().call("VehicleEvent","getBenzRadarSwitch",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCameraR(int a0) { Sim::self().call("VehicleEvent","setBenzCameraR",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCameraR() { return Sim::self().call("VehicleEvent","getBenzCameraR",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzDayLightSwitch(int a0) { Sim::self().call("VehicleEvent","setBenzDayLightSwitch",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzDayLightSwitch() { return Sim::self().call("VehicleEvent","getBenzDayLightSwitch",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setDistanceWarning(int a0) { Sim::self().call("VehicleEvent","setDistanceWarning",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getDistanceWarning() { return Sim::self().call("VehicleEvent","getDistanceWarning",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setPianliWarning(int a0) { Sim::self().call("VehicleEvent","setPianliWarning",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getPianliWarning() { return Sim::self().call("VehicleEvent","getPianliWarning",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setZhinengzhaming(int a0) { Sim::self().call("VehicleEvent","setZhinengzhaming",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getZhinengzhaoming() { return Sim::self().call("VehicleEvent","getZhinengzhaoming",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setAnquandaitiaojie(int a0) { Sim::self().call("VehicleEvent","setAnquandaitiaojie",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getAnquandaitiaojie() { return Sim::self().call("VehicleEvent","getAnquandaitiaojie",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setZhongyangmensuofankui(int a0) { Sim::self().call("VehicleEvent","setZhongyangmensuofankui",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getZhongyangmensuofankui() { return Sim::self().call("VehicleEvent","getZhongyangmensuofankui",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setJinguangdeng(int a0) { Sim::self().call("VehicleEvent","setJinguangdeng",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getJinguangdeng() { return Sim::self().call("VehicleEvent","getJinguangdeng",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setZishiyingdadeng(int a0) { Sim::self().call("VehicleEvent","setZishiyingdadeng",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getZishiyingdadeng() { return Sim::self().call("VehicleEvent","getZishiyingdadeng",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzEspTestMode(int a0) { Sim::self().call("VehicleEvent","setBenzEspTestMode",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzEspTestMode() { return Sim::self().call("VehicleEvent","getBenzEspTestMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCEspSwitch(int a0) { Sim::self().call("VehicleEvent","setBenzCEspSwitch",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setBenzCpaPlusSwitch(int a0) { Sim::self().call("VehicleEvent","setBenzCpaPlusSwitch",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCpaPlusSwitch() { return Sim::self().call("VehicleEvent","getBenzCpaPlusSwitch",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzAttentionAssist(int a0) { Sim::self().call("VehicleEvent","setBenzAttentionAssist",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzAttentionAssist() { return Sim::self().call("VehicleEvent","getBenzAttentionAssist",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCSpeedLimited(int a0) { Sim::self().call("VehicleEvent","setBenzCSpeedLimited",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setBenzCMoextended(int a0) { Sim::self().call("VehicleEvent","setBenzCMoextended",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setBenzCMangdianfuzhu(int a0) { Sim::self().call("VehicleEvent","setBenzCMangdianfuzhu",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCMangdianfuzhu() { return Sim::self().call("VehicleEvent","getBenzCMangdianfuzhu",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCChedaobaochi(int a0) { Sim::self().call("VehicleEvent","setBenzCChedaobaochi",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCChedaobaochi() { return Sim::self().call("VehicleEvent","getBenzCChedaobaochi",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCZhinengzhaoming(int a0) { Sim::self().call("VehicleEvent","setBenzCZhinengzhaoming",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCZhinengzhaoming() { return Sim::self().call("VehicleEvent","getBenzCZhinengzhaoming",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCJinguangdeng(int a0) { Sim::self().call("VehicleEvent","setBenzCJinguangdeng",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCJinguangdeng() { return Sim::self().call("VehicleEvent","getBenzCJinguangdeng",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCLiangdu(int a0) { Sim::self().call("VehicleEvent","setBenzCLiangdu",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCLiangdu() { return Sim::self().call("VehicleEvent","getBenzCLiangdu",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCRijianXinchengdeng(int a0) { Sim::self().call("VehicleEvent","setBenzCRijianXinchengdeng",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCRijianXinchengdeng() { return Sim::self().call("VehicleEvent","getBenzCRijianXinchengdeng",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCFenWeiLiangDu(int a0) { Sim::self().call("VehicleEvent","setBenzCFenWeiLiangDu",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCFenWeiLiangDu() { return Sim::self().call("VehicleEvent","getBenzCFenWeiLiangDu",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCFenweiyanse(int a0) { Sim::self().call("VehicleEvent","setBenzCFenweiyanse",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCFenweiyanse() { return Sim::self().call("VehicleEvent","getBenzCFenweiyanse",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCDingweizhaoming(int a0) { Sim::self().call("VehicleEvent","setBenzCDingweizhaoming",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCDingweizhaoming() { return Sim::self().call("VehicleEvent","getBenzCDingweizhaoming",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCZhaomingyanshi(int a0) { Sim::self().call("VehicleEvent","setBenzCZhaomingyanshi",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCZhaomingyanshi() { return Sim::self().call("VehicleEvent","getBenzCZhaomingyanshi",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCZidongchemensuo(int a0) { Sim::self().call("VehicleEvent","setBenzCZidongchemensuo",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCZidongchemensuo() { return Sim::self().call("VehicleEvent","getBenzCZidongchemensuo",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCZhongyangmensuoshengyinfankui(int a0) { Sim::self().call("VehicleEvent","setBenzCZhongyangmensuoshengyinfankui",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCZhongyangmensuoshengyinfankui() { return Sim::self().call("VehicleEvent","getBenzCZhongyangmensuoshengyinfankui",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCFangbianchuru(int a0) { Sim::self().call("VehicleEvent","setBenzCFangbianchuru",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCFangbianchuru() { return Sim::self().call("VehicleEvent","getBenzCFangbianchuru",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCAnquandaitiaojie(int a0) { Sim::self().call("VehicleEvent","setBenzCAnquandaitiaojie",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCAnquandaitiaojie() { return Sim::self().call("VehicleEvent","getBenzCAnquandaitiaojie",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCZhediehoushijing(int a0) { Sim::self().call("VehicleEvent","setBenzCZhediehoushijing",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCZhediehoushijing() { return Sim::self().call("VehicleEvent","getBenzCZhediehoushijing",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCRadarSensor(int a0) { Sim::self().call("VehicleEvent","setBenzCRadarSensor",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCRadarSensor() { return Sim::self().call("VehicleEvent","getBenzCRadarSensor",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCBrakeSystem(int a0) { Sim::self().call("VehicleEvent","setBenzCBrakeSystem",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCBrakeSystem() { return Sim::self().call("VehicleEvent","getBenzCBrakeSystem",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setBenzCAEB(int a0) { Sim::self().call("VehicleEvent","setBenzCAEB",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getBenzCAEB() { return Sim::self().call("VehicleEvent","getBenzCAEB",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzAdBlueVol() { return Sim::self().call("VehicleEvent","getBenzAdBlueVol",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzAdBlueTextId() { return Sim::self().call("VehicleEvent","getBenzAdBlueTextId",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzAdBlueTextMileage() { return Sim::self().call("VehicleEvent","getBenzAdBlueTextMileage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzAdBlueVolRed() { return Sim::self().call("VehicleEvent","getBenzAdBlueVolRed",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCBopianJiantou() { return Sim::self().call("VehicleEvent","getBenzCBopianJiantou",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCBopianNumber() { return Sim::self().call("VehicleEvent","getBenzCBopianNumber",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCEcoJiasuStatus() { return Sim::self().call("VehicleEvent","getBenzCEcoJiasuStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCEcoJiansuStatus() { return Sim::self().call("VehicleEvent","getBenzCEcoJiansuStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCEcoPinghengStatus() { return Sim::self().call("VehicleEvent","getBenzCEcoPinghengStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCEcoZhengquanStatus() { return Sim::self().call("VehicleEvent","getBenzCEcoZhengquanStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCEcoJiasuVol() { return Sim::self().call("VehicleEvent","getBenzCEcoJiasuVol",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCEcoJiansuVol() { return Sim::self().call("VehicleEvent","getBenzCEcoJiansuVol",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCEcoPinghengVol() { return Sim::self().call("VehicleEvent","getBenzCEcoPinghengVol",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getBenzCEcoMileages() { return Sim::self().call("VehicleEvent","getBenzCEcoMileages",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getBenzCChargeVol() { return Sim::self().call("VehicleEvent","getBenzCChargeVol",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCLdws() { return Sim::self().call("VehicleEvent","getBenzCLdws",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCLkas() { return Sim::self().call("VehicleEvent","getBenzCLkas",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzCPTS() { return Sim::self().call("VehicleEvent","getBenzCPTS",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzRadarStatus() { return Sim::self().call("VehicleEvent","getBenzRadarStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzRadarFrontLeft() { return Sim::self().call("VehicleEvent","getBenzRadarFrontLeft",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzRadarFrontRight() { return Sim::self().call("VehicleEvent","getBenzRadarFrontRight",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzAccShow() { return Sim::self().call("VehicleEvent","getBenzAccShow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzAccLineColor() { return Sim::self().call("VehicleEvent","getBenzAccLineColor",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzAccLineStatus() { return Sim::self().call("VehicleEvent","getBenzAccLineStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzAccCarColor() { return Sim::self().call("VehicleEvent","getBenzAccCarColor",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzAccCarStatus() { return Sim::self().call("VehicleEvent","getBenzAccCarStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzAccCarDistance() { return Sim::self().call("VehicleEvent","getBenzAccCarDistance",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzAccLineDistance() { return Sim::self().call("VehicleEvent","getBenzAccLineDistance",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAttentionAssistFatigueBar() { return Sim::self().call("VehicleEvent","getAttentionAssistFatigueBar",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAttentionAssistFatigueState() { return Sim::self().call("VehicleEvent","getAttentionAssistFatigueState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAttentionAssistDrivingHour() { return Sim::self().call("VehicleEvent","getAttentionAssistDrivingHour",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAttentionAssistDrivingMin() { return Sim::self().call("VehicleEvent","getAttentionAssistDrivingMin",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAttentionAssistAlarmString() { return Sim::self().call("VehicleEvent","getAttentionAssistAlarmString",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzChassisShow() { return Sim::self().call("VehicleEvent","getBenzChassisShow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzChassisUp() { return Sim::self().call("VehicleEvent","getBenzChassisUp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzChassisDown() { return Sim::self().call("VehicleEvent","getBenzChassisDown",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzChassisLevel() { return Sim::self().call("VehicleEvent","getBenzChassisLevel",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBenzChassisText(int a0) { return Sim::self().call("VehicleEvent","getBenzChassisText",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getSocPercentage() { return Sim::self().call("VehicleEvent","getSocPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCellPower() { return Sim::self().call("VehicleEvent","getCellPower",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTeslaAccState() { return Sim::self().call("VehicleEvent","getTeslaAccState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTeslaAccFollowLevel() { return Sim::self().call("VehicleEvent","getTeslaAccFollowLevel",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTeslaAccFollowDistance() { return Sim::self().call("VehicleEvent","getTeslaAccFollowDistance",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getChargingInterfaceState() { return Sim::self().call("VehicleEvent","getChargingInterfaceState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getChargingMode() { return Sim::self().call("VehicleEvent","getChargingMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getEnergeValue() { return Sim::self().call("VehicleEvent","getEnergeValue",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getEnergyState() { return Sim::self().call("VehicleEvent","getEnergyState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getEnergyPercentage() { return Sim::self().call("VehicleEvent","getEnergyPercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getChargeTotal() { return Sim::self().call("VehicleEvent","getChargeTotal",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getDischargeTotal() { return Sim::self().call("VehicleEvent","getDischargeTotal",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getChargeCycles() { return Sim::self().call("VehicleEvent","getChargeCycles",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getDischargeCycles() { return Sim::self().call("VehicleEvent","getDischargeCycles",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getCellVoltMax() { return Sim::self().call("VehicleEvent","getCellVoltMax",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getCellVoltMid() { return Sim::self().call("VehicleEvent","getCellVoltMid",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getCellVoltMin() { return Sim::self().call("VehicleEvent","getCellVoltMin",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getCellImbalance() { return Sim::self().call("VehicleEvent","getCellImbalance",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getNominalFullPack() { return Sim::self().call("VehicleEvent","getNominalFullPack",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getEnergyBuffer() { return Sim::self().call("VehicleEvent","getEnergyBuffer",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getFullPackWhenNew() { return Sim::self().call("VehicleEvent","getFullPackWhenNew",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getDcChargeTotal() { return Sim::self().call("VehicleEvent","getDcChargeTotal",QVariantList{}).value<float>(); }
 Q_INVOKABLE float getAcChargeTotal() { return Sim::self().call("VehicleEvent","getAcChargeTotal",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getBrickIndex() { return Sim::self().call("VehicleEvent","getBrickIndex",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getBrickVoltage(int a0) { return Sim::self().call("VehicleEvent","getBrickVoltage",QVariantList{QVariant::fromValue(a0)}).value<float>(); }
 Q_INVOKABLE int getAutoPilottState() { return Sim::self().call("VehicleEvent","getAutoPilottState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAutoPilotHandsState() { return Sim::self().call("VehicleEvent","getAutoPilotHandsState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBlindWarningState() { return Sim::self().call("VehicleEvent","getBlindWarningState",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setMaseratiSettings(int a0, int a1) { Sim::self().call("VehicleEvent","setMaseratiSettings",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setMaseratiTripReset(int a0) { Sim::self().call("VehicleEvent","setMaseratiTripReset",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setMaseratiStartStopAvgFuelReset() { Sim::self().call("VehicleEvent","setMaseratiStartStopAvgFuelReset",QVariantList{}); }
 Q_INVOKABLE int getMaseratiStopStartInfo() { return Sim::self().call("VehicleEvent","getMaseratiStopStartInfo",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMaseratiShiftState() { return Sim::self().call("VehicleEvent","getMaseratiShiftState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMaseratiTorquePercentage(int a0) { return Sim::self().call("VehicleEvent","getMaseratiTorquePercentage",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getMaseratiTorqueState() { return Sim::self().call("VehicleEvent","getMaseratiTorqueState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMaseratiCompass() { return Sim::self().call("VehicleEvent","getMaseratiCompass",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getMaseratiAvgFuel() { return Sim::self().call("VehicleEvent","getMaseratiAvgFuel",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getMaseratiEPBState() { return Sim::self().call("VehicleEvent","getMaseratiEPBState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMaseratiStopStartState() { return Sim::self().call("VehicleEvent","getMaseratiStopStartState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMaseratiPassengerState() { return Sim::self().call("VehicleEvent","getMaseratiPassengerState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMaseratiHeadLightAngle() { return Sim::self().call("VehicleEvent","getMaseratiHeadLightAngle",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrTorque() { return Sim::self().call("VehicleEvent","getGtrTorque",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrAccelPedal() { return Sim::self().call("VehicleEvent","getGtrAccelPedal",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrBrakePedal() { return Sim::self().call("VehicleEvent","getGtrBrakePedal",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrBoost() { return Sim::self().call("VehicleEvent","getGtrBoost",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrFuelFlow() { return Sim::self().call("VehicleEvent","getGtrFuelFlow",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrEngineOilTemp() { return Sim::self().call("VehicleEvent","getGtrEngineOilTemp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrEngineOilPres() { return Sim::self().call("VehicleEvent","getGtrEngineOilPres",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrTransilTemp() { return Sim::self().call("VehicleEvent","getGtrTransilTemp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrTransOilPres() { return Sim::self().call("VehicleEvent","getGtrTransOilPres",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrCorneringG() { return Sim::self().call("VehicleEvent","getGtrCorneringG",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrAccelG() { return Sim::self().call("VehicleEvent","getGtrAccelG",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrBrakingG() { return Sim::self().call("VehicleEvent","getGtrBrakingG",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGtrBoost_i() { return Sim::self().call("VehicleEvent","getGtrBoost_i",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getStorageState(int a0) { return Sim::self().call("VehicleEvent","getStorageState",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE QString getLifeCycle(int a0) { return Sim::self().call("VehicleEvent","getLifeCycle",QVariantList{QVariant::fromValue(a0)}).value<QString>(); }
 Q_INVOKABLE int getGpsFixedStatus() { return Sim::self().call("VehicleEvent","getGpsFixedStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE double getGpsLatitude() { return Sim::self().call("VehicleEvent","getGpsLatitude",QVariantList{}).value<double>(); }
 Q_INVOKABLE double getGpsLongitude() { return Sim::self().call("VehicleEvent","getGpsLongitude",QVariantList{}).value<double>(); }
 Q_INVOKABLE double getGpsAltitude() { return Sim::self().call("VehicleEvent","getGpsAltitude",QVariantList{}).value<double>(); }
 Q_INVOKABLE double getGpsBearing() { return Sim::self().call("VehicleEvent","getGpsBearing",QVariantList{}).value<double>(); }
 Q_INVOKABLE double getGpsAccuracy() { return Sim::self().call("VehicleEvent","getGpsAccuracy",QVariantList{}).value<double>(); }
 Q_INVOKABLE int getGpsSNR() { return Sim::self().call("VehicleEvent","getGpsSNR",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGpsInUsed() { return Sim::self().call("VehicleEvent","getGpsInUsed",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getGpsInView() { return Sim::self().call("VehicleEvent","getGpsInView",QVariantList{}).value<int>(); }
 Q_INVOKABLE QString getGpsIsFixed() { return Sim::self().call("VehicleEvent","getGpsIsFixed",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getGpsNmea(int a0) { return Sim::self().call("VehicleEvent","getGpsNmea",QVariantList{QVariant::fromValue(a0)}).value<QString>(); }
 Q_INVOKABLE void setDrivingModeAnimationView(int a0, QString a1, int a2, QString a3) { Sim::self().call("VehicleEvent","setDrivingModeAnimationView",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2),QVariant::fromValue(a3)}); }
 Q_INVOKABLE void setDrivingModeAnimationEnabled(int a0) { Sim::self().call("VehicleEvent","setDrivingModeAnimationEnabled",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setDrivingModeAnimationIndex(int a0) { Sim::self().call("VehicleEvent","setDrivingModeAnimationIndex",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setCamera(int a0, int a1) { Sim::self().call("VehicleEvent","setCamera",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setCameraView(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9) { Sim::self().call("VehicleEvent","setCameraView",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2),QVariant::fromValue(a3),QVariant::fromValue(a4),QVariant::fromValue(a5),QVariant::fromValue(a6),QVariant::fromValue(a7),QVariant::fromValue(a8),QVariant::fromValue(a9)}); }
 Q_INVOKABLE void setCamera2(int a0, int a1) { Sim::self().call("VehicleEvent","setCamera2",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setCameraView2(int a0, int a1, int a2, int a3, int a4, int a5) { Sim::self().call("VehicleEvent","setCameraView2",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2),QVariant::fromValue(a3),QVariant::fromValue(a4),QVariant::fromValue(a5)}); }
 Q_INVOKABLE int getCameraStatus() { return Sim::self().call("VehicleEvent","getCameraStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCameraLock() { return Sim::self().call("VehicleEvent","getCameraLock",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMediaImageFileCount(int a0) { return Sim::self().call("VehicleEvent","getMediaImageFileCount",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE QString getMeidaImageFileName(int a0, int a1) { return Sim::self().call("VehicleEvent","getMeidaImageFileName",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}).value<QString>(); }
 Q_INVOKABLE QString getMediaImageFile(int a0) { return Sim::self().call("VehicleEvent","getMediaImageFile",QVariantList{QVariant::fromValue(a0)}).value<QString>(); }
 Q_INVOKABLE int getFactoryAgingtest() { return Sim::self().call("VehicleEvent","getFactoryAgingtest",QVariantList{}).value<int>(); }
 Q_INVOKABLE QString getFactoryAgingtestVer() { return Sim::self().call("VehicleEvent","getFactoryAgingtestVer",QVariantList{}).value<QString>(); }
 Q_INVOKABLE void setUpdate(int a0, int a1, QString a2) { Sim::self().call("VehicleEvent","setUpdate",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE void setShellCmd(QString a0) { Sim::self().call("VehicleEvent","setShellCmd",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getMcuUpdatePercentage() { return Sim::self().call("VehicleEvent","getMcuUpdatePercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMcuUpdateStatus() { return Sim::self().call("VehicleEvent","getMcuUpdateStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getMcuUpdateFileCount(int a0) { return Sim::self().call("VehicleEvent","getMcuUpdateFileCount",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE QString getMcuUpdateFileName(int a0, int a1) { return Sim::self().call("VehicleEvent","getMcuUpdateFileName",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}).value<QString>(); }
 Q_INVOKABLE QString getMcuUpdateFile(int a0) { return Sim::self().call("VehicleEvent","getMcuUpdateFile",QVariantList{QVariant::fromValue(a0)}).value<QString>(); }
 Q_INVOKABLE int getShellCmdFileCount(int a0) { return Sim::self().call("VehicleEvent","getShellCmdFileCount",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE QString getShellCmdFileName(int a0, int a1) { return Sim::self().call("VehicleEvent","getShellCmdFileName",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}).value<QString>(); }
 Q_INVOKABLE QString getShellCmdFile(int a0) { return Sim::self().call("VehicleEvent","getShellCmdFile",QVariantList{QVariant::fromValue(a0)}).value<QString>(); }
 Q_INVOKABLE int getBtUpdatePercentage() { return Sim::self().call("VehicleEvent","getBtUpdatePercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBtUpdateStatus() { return Sim::self().call("VehicleEvent","getBtUpdateStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBtUpdateFileCount(int a0) { return Sim::self().call("VehicleEvent","getBtUpdateFileCount",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE QString getBtUpdateFileName(int a0, int a1) { return Sim::self().call("VehicleEvent","getBtUpdateFileName",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}).value<QString>(); }
 Q_INVOKABLE QString getBtUpdateFile(int a0) { return Sim::self().call("VehicleEvent","getBtUpdateFile",QVariantList{QVariant::fromValue(a0)}).value<QString>(); }
 Q_INVOKABLE int getSystemUpdatePercentage() { return Sim::self().call("VehicleEvent","getSystemUpdatePercentage",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getSystemUpdateStatus() { return Sim::self().call("VehicleEvent","getSystemUpdateStatus",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getSystemUpdateFileCount(int a0) { return Sim::self().call("VehicleEvent","getSystemUpdateFileCount",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE QString getSystemUpdateFileName(int a0, int a1) { return Sim::self().call("VehicleEvent","getSystemUpdateFileName",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}).value<QString>(); }
 Q_INVOKABLE QString getSystemUpdateFile(int a0) { return Sim::self().call("VehicleEvent","getSystemUpdateFile",QVariantList{QVariant::fromValue(a0)}).value<QString>(); }
 Q_INVOKABLE int getKycCommonAlarm(int a0) { return Sim::self().call("VehicleEvent","getKycCommonAlarm",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getKycNotify(int a0) { return Sim::self().call("VehicleEvent","getKycNotify",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE int getKycNotifyMax() { return Sim::self().call("VehicleEvent","getKycNotifyMax",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseLda() { return Sim::self().call("VehicleEvent","getCruiseLda",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseLdw() { return Sim::self().call("VehicleEvent","getCruiseLdw",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseLdp() { return Sim::self().call("VehicleEvent","getCruiseLdp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseBsw() { return Sim::self().call("VehicleEvent","getCruiseBsw",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseBsi() { return Sim::self().call("VehicleEvent","getCruiseBsi",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseBci() { return Sim::self().call("VehicleEvent","getCruiseBci",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseDca() { return Sim::self().call("VehicleEvent","getCruiseDca",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseFeb() { return Sim::self().call("VehicleEvent","getCruiseFeb",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseAcc() { return Sim::self().call("VehicleEvent","getCruiseAcc",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseFcw() { return Sim::self().call("VehicleEvent","getCruiseFcw",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseAcive() { return Sim::self().call("VehicleEvent","getCruiseAcive",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getCruiseSpeedBlinking() { return Sim::self().call("VehicleEvent","getCruiseSpeedBlinking",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTcs() { return Sim::self().call("VehicleEvent","getTcs",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getEsp() { return Sim::self().call("VehicleEvent","getEsp",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getRadarMax() { return Sim::self().call("VehicleEvent","getRadarMax",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBoost() { return Sim::self().call("VehicleEvent","getBoost",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAutoMode() { return Sim::self().call("VehicleEvent","getAutoMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE QString getMediaCurrentInfo1() { return Sim::self().call("VehicleEvent","getMediaCurrentInfo1",QVariantList{}).value<QString>(); }
 Q_INVOKABLE int getMediaCurrentInfos(int a0) { return Sim::self().call("VehicleEvent","getMediaCurrentInfos",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setFordFalconSetup(int a0, int a1, int a2) { Sim::self().call("VehicleEvent","setFordFalconSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE int getFordFalconSetup(int a0) { return Sim::self().call("VehicleEvent","getFordFalconSetup",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setFordShelbySetup(int a0, int a1, int a2) { Sim::self().call("VehicleEvent","setFordShelbySetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE int getFordShelbySetup(int a0) { return Sim::self().call("VehicleEvent","getFordShelbySetup",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setHondaSetup(int a0, int a1) { Sim::self().call("VehicleEvent","setHondaSetup",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setHondaOilRangeReset() { Sim::self().call("VehicleEvent","setHondaOilRangeReset",QVariantList{}); }
 Q_INVOKABLE int getHondaLda() { return Sim::self().call("VehicleEvent","getHondaLda",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHondaFeb() { return Sim::self().call("VehicleEvent","getHondaFeb",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHondaSecurtyFault() { return Sim::self().call("VehicleEvent","getHondaSecurtyFault",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHondaOilRange() { return Sim::self().call("VehicleEvent","getHondaOilRange",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getHondaTrafficId() { return Sim::self().call("VehicleEvent","getHondaTrafficId",QVariantList{}).value<int>(); }
};

class LinkEvent : public QQuickItem {
 Q_OBJECT
public:
 enum PLATFORM_TYPE { PLATFORM_TYPE_NONE=0, PLATFORM_TYPE_T113=1, PLATFORM_TYPE_T507=2 }; Q_ENUM(PLATFORM_TYPE)
 enum LINK_MODE { LINK_MODE_CARPLAY=0, LINK_MODE_AUTO=1, LINK_MODE_CARLIFE=2, LINK_MODE_CARLINK=3, LINK_MODE_HICAR=4, LINK_MODE_AIRPLAY=5, LINK_MODE_AOA=6, LINK_MODE_NONE=255 }; Q_ENUM(LINK_MODE)
 enum UPDATE_TYPE { UPDATE_TYPE_NONE=0, UPDATE_TYPE_MCU=1, UPDATE_TYPE_SYSTEM=2 }; Q_ENUM(UPDATE_TYPE)
 enum BOARD_TYPE { BOARD_TYPE_ZCD8001=0, BOARD_TYPE_ZCD8002=1, BOARD_TYPE_ZCDPNDX=2, BOARD_TYPE_MOTORCYCLE=3, BOARD_TYPE_PND001=4, BOARD_TYPE_DASHBOARD=5 }; Q_ENUM(BOARD_TYPE)
 enum ALARM_TYPE { ALARM_TYPE_OIL=0, ALARM_TYPE_OBD=1, ALARM_TYPE_HIBEAN=2, ALARM_TYPE_WIDTH_LAMP=3 }; Q_ENUM(ALARM_TYPE)
 enum KEYCODE { KEYCODE_NOKEY=0, KEYCODE_POWER=1, KEYCODE_VOLUP=2, KEYCODE_VOLDOWN=3, KEYCODE_MUTE=4, KEYCODE_BEEP=5, KEYCODE_SLEEP=6, KEYCODE_REDIAL=7, KEYCODE_ANSWER=8, KEYCODE_REJECT=9, KEYCODE_HANGUP=10, KEYCODE_EXCHANGE=11, KEYCODE_PREV=12, KEYCODE_PLAYPAUSE=13, KEYCODE_STOP=14, KEYCODE_PAUSE=15, KEYCODE_PLAY=16, KEYCODE_NEXT=17, KEYCODE_FB=18, KEYCODE_FB_STOP=19, KEYCODE_FF=20, KEYCODE_FF_STOP=21, KEYCODE_USB_ONOFF=22 }; Q_ENUM(KEYCODE)
 Q_PROPERTY(int port MEMBER p_port)
 Q_PROPERTY(int baudrate MEMBER p_baudrate)
 Q_PROPERTY(int platform MEMBER p_platform)
 Q_PROPERTY(int board MEMBER p_board)
 Q_PROPERTY(int mfi MEMBER p_mfi)
 Q_PROPERTY(int mode MEMBER p_mode)
 Q_PROPERTY(int acc MEMBER p_acc)
 Q_PROPERTY(int focus MEMBER p_focus)
 Q_PROPERTY(int rightHand MEMBER p_rightHand)
 Q_PROPERTY(int nightMode MEMBER p_nightMode)
 Q_PROPERTY(int camera MEMBER p_camera)
 Q_PROPERTY(int phoneAudio MEMBER p_phoneAudio)
 Q_PROPERTY(int toneEnabled MEMBER p_toneEnabled)
 Q_PROPERTY(int splashEnd MEMBER p_splashEnd)
 Q_PROPERTY(int btEnabled MEMBER p_btEnabled)
 Q_PROPERTY(int volume MEMBER p_volume)
 Q_PROPERTY(int wf480 MEMBER p_wf480)
 Q_PROPERTY(int kalos MEMBER p_kalos)
 Q_PROPERTY(int decodeRotation MEMBER p_decodeRotation)
 Q_PROPERTY(QString uuid MEMBER p_uuid)
 Q_PROPERTY(QString ssid MEMBER p_ssid)
 Q_PROPERTY(QString auth MEMBER p_auth)
 Q_PROPERTY(QString airplay MEMBER p_airplay)
 Q_PROPERTY(int channel MEMBER p_channel)
 int p_port{};
 int p_baudrate{};
 int p_platform{};
 int p_board{};
 int p_mfi{};
 int p_mode{};
 int p_acc{};
 int p_focus{};
 int p_rightHand{};
 int p_nightMode{};
 int p_camera{};
 int p_phoneAudio{};
 int p_toneEnabled{};
 int p_splashEnd{};
 int p_btEnabled{};
 int p_volume{};
 int p_wf480{};
 int p_kalos{};
 int p_decodeRotation{};
 QString p_uuid{};
 QString p_ssid{};
 QString p_auth{};
 QString p_airplay{};
 int p_channel{};
 explicit LinkEvent(QQuickItem*p=nullptr):QQuickItem(p){ Sim::self().attach(this); }
signals:
 void readyNotify();
 void btConnectChanged();
 void btNameMacNotify();
 void phoneNameMacNotify();
 void adcNotify();
 void motorInfo();
 void wf480raKeyNotify();
 void mcuVersionNotify();
 void updateMcuPercentageNotify();
 void updateMcuSameFileNotify();
 void linkModeChanged();
 void linkRequestViewParam();
 void linkSessionChanged();
 void linkRotationChanged();
 void linkBackToHu();
 void linkBackToPhone();
 void linkCpPhoneCallOn();
 void linkCpPhoneCallOff();
 void linkCpTurnByTurnOn();
 void linkCpSpeechOnOff();
 void linkPhoneType();
public:
 Q_INVOKABLE QString getPluginsVersion() { return Sim::self().call("LinkEvent","getPluginsVersion",QVariantList{}).value<QString>(); }
 Q_INVOKABLE QString getMcuVersion() { return Sim::self().call("LinkEvent","getMcuVersion",QVariantList{}).value<QString>(); }
 Q_INVOKABLE int getWf480raKey() { return Sim::self().call("LinkEvent","getWf480raKey",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getWf480raState() { return Sim::self().call("LinkEvent","getWf480raState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getBtConnected() { return Sim::self().call("LinkEvent","getBtConnected",QVariantList{}).value<int>(); }
 Q_INVOKABLE QString getPhoneNameMac() { return Sim::self().call("LinkEvent","getPhoneNameMac",QVariantList{}).value<QString>(); }
 Q_INVOKABLE int getPhoneCallState() { return Sim::self().call("LinkEvent","getPhoneCallState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getTurnByTurnOnState() { return Sim::self().call("LinkEvent","getTurnByTurnOnState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getSpeechModeState() { return Sim::self().call("LinkEvent","getSpeechModeState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAdcState() { return Sim::self().call("LinkEvent","getAdcState",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getAdcKey() { return Sim::self().call("LinkEvent","getAdcKey",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getOdo() { return Sim::self().call("LinkEvent","getOdo",QVariantList{}).value<int>(); }
 Q_INVOKABLE float getTrip() { return Sim::self().call("LinkEvent","getTrip",QVariantList{}).value<float>(); }
 Q_INVOKABLE int getAlarm(int a0) { return Sim::self().call("LinkEvent","getAlarm",QVariantList{QVariant::fromValue(a0)}).value<int>(); }
 Q_INVOKABLE void setFocus(int a0) { Sim::self().call("LinkEvent","setFocus",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setRightHand(int a0) { Sim::self().call("LinkEvent","setRightHand",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setNightMode(int a0) { Sim::self().call("LinkEvent","setNightMode",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setCamera(int a0) { Sim::self().call("LinkEvent","setCamera",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getLinkSession() { return Sim::self().call("LinkEvent","getLinkSession",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getLinkMode() { return Sim::self().call("LinkEvent","getLinkMode",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getLinkRotation() { return Sim::self().call("LinkEvent","getLinkRotation",QVariantList{}).value<int>(); }
 Q_INVOKABLE int getLinkPhoneType() { return Sim::self().call("LinkEvent","getLinkPhoneType",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setKey(int a0) { Sim::self().call("LinkEvent","setKey",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setFactoryReset() { Sim::self().call("LinkEvent","setFactoryReset",QVariantList{}); }
 Q_INVOKABLE void setBtMacPair(QString a0) { Sim::self().call("LinkEvent","setBtMacPair",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setVolume(int a0) { Sim::self().call("LinkEvent","setVolume",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setWf480(int a0) { Sim::self().call("LinkEvent","setWf480",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setKalos(int a0) { Sim::self().call("LinkEvent","setKalos",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setDecodeRotation(int a0) { Sim::self().call("LinkEvent","setDecodeRotation",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE int getDecodeRotation() { return Sim::self().call("LinkEvent","getDecodeRotation",QVariantList{}).value<int>(); }
 Q_INVOKABLE void setRtc(QString a0) { Sim::self().call("LinkEvent","setRtc",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setToneEnabled(int a0) { Sim::self().call("LinkEvent","setToneEnabled",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setAudio(int a0) { Sim::self().call("LinkEvent","setAudio",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setBtEnabled(int a0) { Sim::self().call("LinkEvent","setBtEnabled",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setLinkKey(int a0, int a1) { Sim::self().call("LinkEvent","setLinkKey",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setLinkKeyCode(int a0, int a1) { Sim::self().call("LinkEvent","setLinkKeyCode",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setLinkFocus(int a0) { Sim::self().call("LinkEvent","setLinkFocus",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void setLinkTouch(int a0, int a1, int a2) { Sim::self().call("LinkEvent","setLinkTouch",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}); }
 Q_INVOKABLE void setLinkView(int a0, int a1) { Sim::self().call("LinkEvent","setLinkView",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE void setLinkViewParam(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13) { Sim::self().call("LinkEvent","setLinkViewParam",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2),QVariant::fromValue(a3),QVariant::fromValue(a4),QVariant::fromValue(a5),QVariant::fromValue(a6),QVariant::fromValue(a7),QVariant::fromValue(a8),QVariant::fromValue(a9),QVariant::fromValue(a10),QVariant::fromValue(a11),QVariant::fromValue(a12),QVariant::fromValue(a13)}); }
 Q_INVOKABLE void setLinkViewKeyParam(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14) { Sim::self().call("LinkEvent","setLinkViewKeyParam",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2),QVariant::fromValue(a3),QVariant::fromValue(a4),QVariant::fromValue(a5),QVariant::fromValue(a6),QVariant::fromValue(a7),QVariant::fromValue(a8),QVariant::fromValue(a9),QVariant::fromValue(a10),QVariant::fromValue(a11),QVariant::fromValue(a12),QVariant::fromValue(a13),QVariant::fromValue(a14)}); }
 Q_INVOKABLE void setLinkCrop(int a0, int a1, int a2, int a3) { Sim::self().call("LinkEvent","setLinkCrop",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2),QVariant::fromValue(a3)}); }
};

class QuickDownload : public QObject {
 Q_OBJECT
public:
 enum Error { ErrorUnknown=0, ErrorUrl=1, ErrorDestination=2, ErrorNetwork=3 }; Q_ENUM(Error)
 Q_PROPERTY(QUrl url MEMBER p_url NOTIFY urlChanged)
 Q_PROPERTY(bool running MEMBER p_running NOTIFY runningChanged)
 Q_PROPERTY(double progress MEMBER p_progress NOTIFY progressChanged)
 Q_PROPERTY(QUrl destination MEMBER p_destination NOTIFY destinationChanged)
 Q_PROPERTY(bool followRedirects MEMBER p_followRedirects NOTIFY followRedirectsChanged)
 Q_PROPERTY(bool overwrite MEMBER p_overwrite NOTIFY overwriteChanged)
 QUrl p_url{};
 bool p_running{};
 double p_progress{};
 QUrl p_destination{};
 bool p_followRedirects{};
 bool p_overwrite{};
 explicit QuickDownload(QObject*p=nullptr):QObject(p){ Sim::self().attach(this); }
signals:
 void urlChanged();
 void cancelChanged();
 void runningChanged();
 void progressChanged();
 void destinationChanged();
 void followRedirectsChanged();
 void overwriteChanged();
 void started();
 void finished();
 void redirected(QUrl a0);
 void update(int a0, int a1);
 void error(int a0, QString a1);
 void networkAccessManagerChanged();
public:
 Q_INVOKABLE void start(QUrl a0) { Sim::self().call("QuickDownload","start",QVariantList{QVariant::fromValue(a0)}); }
 Q_INVOKABLE void start() { Sim::self().call("QuickDownload","start",QVariantList{}); }
 Q_INVOKABLE void stop() { Sim::self().call("QuickDownload","stop",QVariantList{}); }
 Q_INVOKABLE void onReadyRead() { Sim::self().call("QuickDownload","onReadyRead",QVariantList{}); }
 Q_INVOKABLE void onFinished() { Sim::self().call("QuickDownload","onFinished",QVariantList{}); }
 Q_INVOKABLE void onDownloadProgress(qlonglong a0, qlonglong a1) { Sim::self().call("QuickDownload","onDownloadProgress",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
};

class QmlQmqtt : public QObject {
 Q_OBJECT
public:
 Q_PROPERTY(bool autoReconnect MEMBER p_autoReconnect NOTIFY autoReconnectChanged)
 Q_PROPERTY(bool cleanSession MEMBER p_cleanSession NOTIFY cleanSessionChanged)
 Q_PROPERTY(int keepalive MEMBER p_keepalive NOTIFY keepaliveChanged)
 Q_PROPERTY(int port MEMBER p_port NOTIFY portChanged)
 Q_PROPERTY(QString clientId MEMBER p_clientId NOTIFY clientIdChanged)
 Q_PROPERTY(QString host MEMBER p_host NOTIFY hostChanged)
 Q_PROPERTY(QString password MEMBER p_password NOTIFY passwordChanged)
 Q_PROPERTY(QString username MEMBER p_username NOTIFY usernameChanged)
 bool p_autoReconnect{};
 bool p_cleanSession{};
 int p_keepalive{};
 int p_port{};
 QString p_clientId{};
 QString p_host{};
 QString p_password{};
 QString p_username{};
 explicit QmlQmqtt(QObject*p=nullptr):QObject(p){ Sim::self().attach(this); }
signals:
 void autoReconnectChanged(bool a0);
 void cleanSessionChanged(bool a0);
 void keepaliveChanged(int a0);
 void portChanged(int a0);
 void clientIdChanged(QString a0);
 void hostChanged(QString a0);
 void passwordChanged(QString a0);
 void usernameChanged(QString a0);
 void connacked(uchar a0);
 void connected();
 void disconnected();
 void pong();
 void pubacked(uchar a0, ushort a1);
 void subacked(ushort a0, uchar a1);
 void subscribed(QString a0);
 void unsubacked(ushort a0);
 void unsubscribed(QString a0);
 void messageReceived(QString a0, QString a1);
public:
 Q_INVOKABLE void initializeClient() { Sim::self().call("QmlQmqtt","initializeClient",QVariantList{}); }
 Q_INVOKABLE void connect() { Sim::self().call("QmlQmqtt","connect",QVariantList{}); }
 Q_INVOKABLE void disconnect() { Sim::self().call("QmlQmqtt","disconnect",QVariantList{}); }
 Q_INVOKABLE bool isConnected() { return Sim::self().call("QmlQmqtt","isConnected",QVariantList{}).value<bool>(); }
 Q_INVOKABLE void ping() { Sim::self().call("QmlQmqtt","ping",QVariantList{}); }
 Q_INVOKABLE void puback(uchar a0, ushort a1) { Sim::self().call("QmlQmqtt","puback",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}); }
 Q_INVOKABLE ushort publish(QString a0, QString a1, int a2) { return Sim::self().call("QmlQmqtt","publish",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1),QVariant::fromValue(a2)}).value<ushort>(); }
 Q_INVOKABLE ushort publish(QString a0, QString a1) { return Sim::self().call("QmlQmqtt","publish",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}).value<ushort>(); }
 Q_INVOKABLE ushort subscribe(QString a0, int a1) { return Sim::self().call("QmlQmqtt","subscribe",QVariantList{QVariant::fromValue(a0),QVariant::fromValue(a1)}).value<ushort>(); }
 Q_INVOKABLE ushort subscribe(QString a0) { return Sim::self().call("QmlQmqtt","subscribe",QVariantList{QVariant::fromValue(a0)}).value<ushort>(); }
 Q_INVOKABLE void unsubscribe(QString a0) { Sim::self().call("QmlQmqtt","unsubscribe",QVariantList{QVariant::fromValue(a0)}); }
};

