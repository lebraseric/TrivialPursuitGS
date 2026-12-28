/****************************************************
; Fichier: MJuke.h                                  ;
;                                                   ;
;  interface pour l'outil MJuke (TOOL069)           ;
;   a utiliser avec le compilateur C version 1.0    ;
;                                                   ;
; (c) 1988  Stephan HADINGER.                       ;
;                                                   ;
****************************************************/

#ifndef __mjuke__
#define __mjuke__

/* erreurs MJuke */
#define MJStarted      0x4501  /* erreur - MJuke deja inititalise */
#define MJFileErr      0x4502  /* erreur - Fichier Jukebox incorrect */
#define MJNotWErr      0x4503  /* erreur - Fichier Wavebank non charge */
#define MJWNotFound    0x4504  /* erreur - Fichier Wavebank introuvable */
#define MJWErr         0x4505  /* erreur - Fichier Wavebank incorrect */
#define MJMountErr     0x4506  /* erreur - Pas plus de 40 musiques */
#define MJPrefErr      0x4507  /* erreur - Numero de prefixe incorrect */

extern pascal void  MJStartUp()  inline(0x0245, dispatcher);
extern pascal void  MJShutDown() inline(0x0345, dispatcher);
extern pascal int   MJVersion()  inline(0x0445, dispatcher);
extern pascal void  MJReset()    inline(0x0545, dispatcher);
extern pascal int   MJStatus()   inline(0x0645, dispatcher);
extern pascal void  MJMount()    inline(0x0945, dispatcher);
extern pascal void  MJPlay()     inline(0x0A45, dispatcher);
extern pascal void  MJJuke()     inline(0x0B45, dispatcher);
extern pascal void  MJCont()     inline(0x0C45, dispatcher);
extern pascal void  MJStop()     inline(0x0D45, dispatcher);
extern pascal void  MJWave()     inline(0x0E45, dispatcher);
extern pascal void  MJNext()     inline(0x0F45, dispatcher);
extern pascal int   MJSong()     inline(0x1045, dispatcher);
extern pascal int   MJTimer()    inline(0x1145, dispatcher);

#endif
