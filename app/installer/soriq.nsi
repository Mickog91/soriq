; Installeur de Soriq (NSIS, compilé depuis Linux : voir make_installer.sh).
; Installation « par utilisateur » : pas d'administrateur, pas de fenêtre UAC. Les réglages (soriq.ini,
; soriq-reglages.txt) sont écrits à côté du programme, donc le dossier doit rester inscriptible.
Unicode true
!ifndef VERSION
  !define VERSION "0.71"
!endif
!ifndef EXE
  !define EXE "Soriq.exe"
!endif
!define APP "Soriq"
!define UNKEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\Soriq"

Name "${APP}"
OutFile "Soriq-Setup-${VERSION}.exe"
InstallDir "$LOCALAPPDATA\Programs\Soriq"
InstallDirRegKey HKCU "Software\Soriq" "InstallDir"
RequestExecutionLevel user
SetCompressor /SOLID lzma
BrandingText "Soriq ${VERSION}"

!include "MUI2.nsh"
!include "LogicLib.nsh"
!include "FileFunc.nsh"
; « /S /UPDATE » : lancé par Soriq lui-même (Mise à jour) : sans fenêtre, attend sa fermeture, puis le relance.
Var UpdateMode
!define MUI_ICON "..\engine\win\soriq.ico"
!define MUI_UNICON "..\engine\win\soriq.ico"
!define MUI_ABORTWARNING
; Couleurs de l'application : fond #0D0A18, texte #F3F0FA. Images faites par make_art.py (welcome.bmp 164x314, header.bmp 150x57).
!define MUI_BGCOLOR "0D0A18"
!define MUI_TEXTCOLOR "F3F0FA"
!define MUI_HEADERIMAGE
!define MUI_HEADERIMAGE_BITMAP "header.bmp"
!define MUI_HEADERIMAGE_RIGHT
!define MUI_WELCOMEFINISHPAGE_BITMAP "welcome.bmp"
!define MUI_UNWELCOMEFINISHPAGE_BITMAP "welcome.bmp"
!define MUI_FINISHPAGE_RUN "$INSTDIR\Soriq.exe"
!define MUI_FINISHPAGE_RUN_TEXT "$(RunText)"
!define MUI_WELCOMEPAGE_TITLE "Soriq"
!define MUI_WELCOMEPAGE_TEXT "$(WelcomeText)"
; Image d'accueil avec le slogan anglais quand l'installeur parle anglais.
!define MUI_CUSTOMFUNCTION_GUIINIT EnglishArt
!define MUI_CUSTOMFUNCTION_UNGUIINIT un.EnglishArt
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "$(LicenseFile)"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!define MUI_PAGE_CUSTOMFUNCTION_SHOW FinishShow
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

; La case « Lancer Soriq » : Windows dessine son texte en noir (impossible à changer avec le thème). On vide son texte,
; on la réduit à la case seule, et on affiche le texte dans une étiquette claire à côté ; un clic sur l'étiquette coche/décoche.
Var RunLabel
Function RunLabelClick
  Pop $0
  ${NSD_GetState} $mui.FinishPage.Run $0
  ${If} $0 == ${BST_CHECKED}
    ${NSD_SetState} $mui.FinishPage.Run ${BST_UNCHECKED}
  ${Else}
    ${NSD_SetState} $mui.FinishPage.Run ${BST_CHECKED}
  ${EndIf}
FunctionEnd
Function FinishShow
  System::Alloc 16
  Pop $1
  System::Call 'user32::GetWindowRect(p $mui.FinishPage.Run, p $1)'
  System::Call 'user32::MapWindowPoints(p 0, p $mui.FinishPage, p $1, i 2)'
  System::Call '*$1(i .r2, i .r3, i .r4, i .r5)'
  System::Free $1
  IntOp $6 $5 - $3
  IntOp $7 $4 - $2
  IntOp $7 $7 - $6
  IntOp $7 $7 - 4
  IntOp $8 $2 + $6
  IntOp $8 $8 + 4
  SendMessage $mui.FinishPage.Run ${WM_SETTEXT} 0 "STR:"
  System::Call 'user32::SetWindowPos(p $mui.FinishPage.Run, p 0, i $2, i $3, i $6, i $6, i 0x14)'
  ${NSD_CreateLabel} 0 0 10u 10u "$(RunText)"
  Pop $RunLabel
  ${NSD_AddStyle} $RunLabel 0x300
  SetCtlColors $RunLabel "${MUI_TEXTCOLOR}" "${MUI_BGCOLOR}"
  System::Call 'user32::SetWindowPos(p $RunLabel, p 0, i $8, i $3, i $7, i $6, i 0x14)'
  ${NSD_OnClick} $RunLabel RunLabelClick
FunctionEnd
; Deux langues, choisies d'après celle de Windows (comme l'application) : français, sinon anglais (la première de la liste).
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "French"
LicenseLangString LicenseFile ${LANG_ENGLISH} "LICENCE-EN.txt"
LicenseLangString LicenseFile ${LANG_FRENCH} "LICENCE.txt"
LangString RunText ${LANG_ENGLISH} "Launch Soriq"
LangString RunText ${LANG_FRENCH} "Lancer Soriq"
LangString WelcomeText ${LANG_ENGLISH} "The simple mixing console for streamers: lag-free headphone monitoring, VST3 and soundboard.$\r$\n$\r$\nClick Next to install."
LangString WelcomeText ${LANG_FRENCH} "La console de mixage simple pour streamers : retour casque sans décalage, VST3 et soundboard.$\r$\n$\r$\nClique sur Suivant pour installer."
LangString StillRunning ${LANG_ENGLISH} "Soriq is still open. Quit it (notification area icon > Quit Soriq), then continue."
LangString StillRunning ${LANG_FRENCH} "Soriq est encore ouvert. Quitte-le (icône de la zone de notification > Quitter Soriq), puis continue."
LangString UninstallName ${LANG_ENGLISH} "Uninstall Soriq"
LangString UninstallName ${LANG_FRENCH} "Désinstaller Soriq"

Function EnglishArt
  ${If} $LANGUAGE == ${LANG_ENGLISH}
    File "/oname=$PLUGINSDIR\modern-wizard.bmp" "welcome-en.bmp"
  ${EndIf}
FunctionEnd
Function un.EnglishArt
  ${If} $LANGUAGE == ${LANG_ENGLISH}
    File "/oname=$PLUGINSDIR\modern-wizard.bmp" "welcome-en.bmp"
  ${EndIf}
FunctionEnd

VIProductVersion "${VERSION}.0.0"
VIAddVersionKey /LANG=${LANG_ENGLISH} "ProductName" "Soriq"
VIAddVersionKey /LANG=${LANG_ENGLISH} "CompanyName" "MickoG."
VIAddVersionKey /LANG=${LANG_ENGLISH} "FileDescription" "Soriq: the simple mixing console for streamers"
VIAddVersionKey /LANG=${LANG_ENGLISH} "FileVersion" "${VERSION}"
VIAddVersionKey /LANG=${LANG_ENGLISH} "LegalCopyright" "MickoG."
VIAddVersionKey /LANG=${LANG_FRENCH} "ProductName" "Soriq"
VIAddVersionKey /LANG=${LANG_FRENCH} "CompanyName" "MickoG."
VIAddVersionKey /LANG=${LANG_FRENCH} "FileDescription" "Soriq : la console de mixage simple pour streamers"
VIAddVersionKey /LANG=${LANG_FRENCH} "FileVersion" "${VERSION}"
VIAddVersionKey /LANG=${LANG_FRENCH} "LegalCopyright" "MickoG."

; Si Soriq tourne, on lui demande de quitter (message WM_CLOSE à la fenêtre cachée de l'icône), puis on patiente.
!macro StopSoriq
  FindWindow $0 "SoriqTray" ""
  ${If} $0 != 0
    SendMessage $0 ${WM_CLOSE} 0 0
    Sleep 3000
    FindWindow $0 "SoriqTray" ""
    ${If} $0 != 0
      MessageBox MB_ICONEXCLAMATION|MB_OK "$(StillRunning)"
    ${EndIf}
  ${EndIf}
!macroend

Function .onInit
  ${GetParameters} $0
  ClearErrors
  ${GetOptions} $0 "/UPDATE" $1
  ${IfNot} ${Errors}
    StrCpy $UpdateMode 1
    SetSilent silent
    Call WaitSoriq
  ${Else}
    !insertmacro StopSoriq
  ${EndIf}
FunctionEnd

; Mise à jour : Soriq se ferme de lui-même ; on attend que son programme soit libre (30 s au plus), sinon on ne touche à rien.
Function WaitSoriq
  FindWindow $0 "SoriqTray" ""
  ${If} $0 != 0
    SendMessage $0 ${WM_CLOSE} 0 0 /TIMEOUT=2000
  ${EndIf}
  StrCpy $2 0
  ${Do}
    ${IfNot} ${FileExists} "$INSTDIR\Soriq.exe"
      ${ExitDo}
    ${EndIf}
    ClearErrors
    FileOpen $1 "$INSTDIR\Soriq.exe" a
    ${IfNot} ${Errors}
      FileClose $1
      ${ExitDo}
    ${EndIf}
    IntOp $2 $2 + 1
    ${If} $2 > 100
      Abort
    ${EndIf}
    Sleep 300
  ${Loop}
FunctionEnd

Function .onInstSuccess
  ${If} $UpdateMode == 1
    Exec '"$INSTDIR\Soriq.exe" --apres-maj'
  ${EndIf}
FunctionEnd
; Échec en cours de mise à jour : on ne laisse pas la personne sans Soriq.
Function .onInstFailed
  ${If} $UpdateMode == 1
    Exec '"$INSTDIR\Soriq.exe"'
  ${EndIf}
FunctionEnd
Function un.onInit
  !insertmacro StopSoriq
FunctionEnd

Section "Soriq" SecMain
  SectionIn RO
  SetOutPath "$INSTDIR"
  ; Reprise des réglages d'une ancienne version installée sous son premier nom de travail (dossier « Kanalo » : copie des
  ; réglages, puis désinstallation silencieuse de l'ancienne version : raccourcis, démarrage avec Windows, entrée de désinstallation).
  ${If} ${FileExists} "$LOCALAPPDATA\Programs\Kanalo\Uninstall.exe"
    ${IfNot} ${FileExists} "$INSTDIR\soriq.ini"
    ${AndIf} ${FileExists} "$LOCALAPPDATA\Programs\Kanalo\kanalo.ini"
      CopyFiles /SILENT "$LOCALAPPDATA\Programs\Kanalo\kanalo.ini" "$INSTDIR\soriq.ini"
    ${EndIf}
    ${IfNot} ${FileExists} "$INSTDIR\soriq-reglages.txt"
    ${AndIf} ${FileExists} "$LOCALAPPDATA\Programs\Kanalo\kanalo-reglages.txt"
      CopyFiles /SILENT "$LOCALAPPDATA\Programs\Kanalo\kanalo-reglages.txt" "$INSTDIR\soriq-reglages.txt"
    ${EndIf}
    ${IfNot} ${FileExists} "$INSTDIR\soriq-vst.txt"
    ${AndIf} ${FileExists} "$LOCALAPPDATA\Programs\Kanalo\kanalo-vst.txt"
      CopyFiles /SILENT "$LOCALAPPDATA\Programs\Kanalo\kanalo-vst.txt" "$INSTDIR\soriq-vst.txt"
    ${EndIf}
    ExecWait '"$LOCALAPPDATA\Programs\Kanalo\Uninstall.exe" /S _?=$LOCALAPPDATA\Programs\Kanalo'
    Delete "$LOCALAPPDATA\Programs\Kanalo\Uninstall.exe"
    RMDir "$LOCALAPPDATA\Programs\Kanalo"
  ${EndIf}
  File "/oname=Soriq.exe" "${EXE}"
  ${If} $LANGUAGE == ${LANG_ENGLISH}
    File "/oname=LICENCE.txt" "LICENCE-EN.txt"
  ${Else}
    File "LICENCE.txt"
  ${EndIf}
  File "LICENCES-TIERS.txt"
  WriteUninstaller "$INSTDIR\Uninstall.exe"
  CreateDirectory "$SMPROGRAMS\Soriq"
  CreateShortcut "$SMPROGRAMS\Soriq\Soriq.lnk" "$INSTDIR\Soriq.exe"
  ; Le nom du raccourci suit la langue : on retire les deux avant de recréer le bon.
  Delete "$SMPROGRAMS\Soriq\Désinstaller Soriq.lnk"
  Delete "$SMPROGRAMS\Soriq\Uninstall Soriq.lnk"
  CreateShortcut "$SMPROGRAMS\Soriq\$(UninstallName).lnk" "$INSTDIR\Uninstall.exe"
  ; à la mise à jour, un raccourci du bureau que tu as supprimé ne revient pas
  ${If} $UpdateMode != 1
  ${OrIf} ${FileExists} "$DESKTOP\Soriq.lnk"
    CreateShortcut "$DESKTOP\Soriq.lnk" "$INSTDIR\Soriq.exe"
  ${EndIf}
  WriteRegStr HKCU "Software\Soriq" "InstallDir" "$INSTDIR"
  ; Démarrage avec Windows : activé à la première installation, SANS fenêtre (--silencieux : seulement l'icône près de l'horloge).
  ; Aux mises à jour on ne réactive rien si tu l'avais coupé ; si c'était actif, on met juste à jour le chemin.
  ReadRegStr $0 HKCU "Software\Soriq" "AutostartInit"
  ReadRegStr $1 HKCU "Software\Microsoft\Windows\CurrentVersion\Run" "Soriq"
  ${If} $0 == ""
    WriteRegStr HKCU "Software\Soriq" "AutostartInit" "1"
    WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Run" "Soriq" '"$INSTDIR\Soriq.exe" --silencieux'
  ${ElseIf} $1 != ""
    WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Run" "Soriq" '"$INSTDIR\Soriq.exe" --silencieux'
  ${EndIf}
  WriteRegStr HKCU "${UNKEY}" "DisplayName" "Soriq"
  WriteRegStr HKCU "${UNKEY}" "DisplayVersion" "${VERSION}"
  WriteRegStr HKCU "${UNKEY}" "Publisher" "MickoG."
  WriteRegStr HKCU "${UNKEY}" "DisplayIcon" "$INSTDIR\Soriq.exe"
  WriteRegStr HKCU "${UNKEY}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKCU "${UNKEY}" "UninstallString" '"$INSTDIR\Uninstall.exe"'
  WriteRegDWORD HKCU "${UNKEY}" "NoModify" 1
  WriteRegDWORD HKCU "${UNKEY}" "NoRepair" 1
SectionEnd

Section "Uninstall"
  Delete "$INSTDIR\Soriq.exe"
  Delete "$INSTDIR\LICENCE.txt"
  Delete "$INSTDIR\LICENCES-TIERS.txt"
  Delete "$INSTDIR\soriq.log"
  Delete "$INSTDIR\soriq-token.txt"
  Delete "$INSTDIR\Uninstall.exe"
  ; soriq.ini, soriq-reglages.txt et les réglages de plugins restent : ce sont les tiens. Le dossier n'est retiré que s'il est vide.
  RMDir "$INSTDIR"
  Delete "$SMPROGRAMS\Soriq\Soriq.lnk"
  Delete "$SMPROGRAMS\Soriq\Désinstaller Soriq.lnk"
  Delete "$SMPROGRAMS\Soriq\Uninstall Soriq.lnk"
  RMDir "$SMPROGRAMS\Soriq"
  Delete "$DESKTOP\Soriq.lnk"
  DeleteRegValue HKCU "Software\Microsoft\Windows\CurrentVersion\Run" "Soriq"
  DeleteRegKey HKCU "${UNKEY}"
  DeleteRegKey HKCU "Software\Soriq"
SectionEnd
