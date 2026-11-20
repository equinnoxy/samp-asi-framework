/*
	SA:MP ASI Framework
	SA:MP client version switch + samp.dll offsets.
	Offsets source: https://github.com/BlastHackNet/SAMP-API
*/

#pragma once

#define SAMP_037_R1		1
#define SAMP_037_R3_1	2
#define SAMP_037_R5_1	3
#define SAMP_03DL_R1	4

// Pick the target client here or pass /DSAMP_VERSION=SAMP_037_R3_1 from the build.
#ifndef SAMP_VERSION
#define SAMP_VERSION SAMP_037_R1
#endif

#if SAMP_VERSION == SAMP_037_R1
	// Global object pointers (samp.dll + offset -> pointer)
	#define SAMP_INFO_OFFSET                    0x21A0F8	// CNetGame::RefNetGame
	#define SAMP_CHAT_INFO_OFFSET               0x21A0E4	// CChat::RefChat
	#define SAMP_CHAT_INPUT_INFO_OFFSET         0x21A0E8	// CInput::RefInputBox
	#define SAMP_DIALOG_INFO_OFFSET             0x21A0B8	// CDialog::RefDialog
	#define SAMP_KILL_INFO_OFFSET               0x21A0EC	// CDeathWindow::RefDeathWindow
	#define SAMP_SCOREBOARD_INFO_OFFSET         0x21A0B4	// CScoreboard::RefScoreboard
	#define SAMP_MISC_INFO_OFFSET               0x21A10C	// CGame::RefGame
	#define SAMP_CHAT_BUBBLE_INFO_OFFSET        0x21A0DC	// CChatBubble::RefChatBubble
	#define SAMP_SPAWNSCREEN_INFO_OFFSET        0x21A0F4	// CSpawnScreen::RefSpawnScreen
	#define SAMP_AUDIOSTREAM_INFO_OFFSET        0x21A0F0	// CAudioStream::RefAudioStream
	#define SAMP_FONTRENDERER_INFO_OFFSET       0x21A0FC	// CFonts::RefFontRenderer
	#define SAMP_LABEL_INFO_OFFSET              0x21A0C0	// CLabel::RefLabel
	#define SAMP_CONFIG_INFO_OFFSET             0x21A0E0	// CConfig::RefConfig
	#define SAMP_HELPDIALOG_INFO_OFFSET         0x21A0D8	// CHelpDialog::RefHelpDialog
	#define SAMP_NETSTATS_INFO_OFFSET           0x21A0D0	// CNetStats::RefNetStats
	#define SAMP_SRVNETSTATS_INFO_OFFSET        0x21A0D4	// CSrvNetStats::RefServerNetStatistics
	#define SAMP_PLAYERTAGS_INFO_OFFSET         0x21A0B0	// CPlayerTags::RefPlayerTags
	#define SAMP_TEXTDRAWSELECT_INFO_OFFSET     0x21A0CC	// CTextDrawSelection::RefTextDrawSelection
	#define SAMP_OBJECTSELECT_INFO_OFFSET       0x21A0C8	// CObjectSelection::RefObjectSelection
	#define SAMP_OBJECTEDIT_INFO_OFFSET         0x21A0C4	// CObjectEdit::RefObjectEdit
	#define SAMP_LICENSEPLATE_INFO_OFFSET       0x21A100	// CLicensePlate::RefLicensePlateManager
	#define SAMP_MATERIALTEXT_INFO_OFFSET       0x21A104	// CObjectMaterialText::RefObjectMaterialTextManager
	#define SAMP_SETTINGS_OFFSET                0x219760	// Settings::RefSettings
	#define SAMP_D3DDEVICE_OFFSET               0x21A0A8	// GUI::RefDevice
	#define SAMP_ONFOOT_SENDRATE_OFFSET         0x0EC0A8	// CLocalPlayer::RefOnfootSendrate
	#define SAMP_INCAR_SENDRATE_OFFSET          0x0EC0AC	// CLocalPlayer::RefIncarSendrate
	#define SAMP_FIRING_SENDRATE_OFFSET         0x0EC0B0	// CLocalPlayer::RefFiringSendrate
	#define SAMP_SEND_MULTIPLIER_OFFSET         0x0EC0B4	// CLocalPlayer::RefSendMultiplier
	// Functions
	#define SAMP_FUNC_ADDTOCHATWND              0x064010	// CChat::AddEntry
	#define SAMP_FUNC_ADDCHATMESSAGE            0x0645A0	// CChat::AddMessage
	#define SAMP_FUNC_ADDCLIENTCMD              0x065AD0	// CInput::AddCommand
	#define SAMP_FUNC_SENDINPUT                 0x065C60	// CInput::Send
	#define SAMP_FUNC_OPENINPUT                 0x0657E0	// CInput::Open
	#define SAMP_FUNC_CLOSEINPUT                0x0658E0	// CInput::Close
	#define SAMP_FUNC_RESTARTGAME               0x00A060	// CNetGame::ShutdownForRestart
	#define SAMP_FUNC_DIALOG_SHOW               0x06B9C0	// CDialog::Show
	#define SAMP_FUNC_DIALOG_CLOSE              0x06C040	// CDialog::Close
	#define SAMP_FUNC_SCOREBOARD_ENABLE         0x06AD30	// CScoreboard::Enable
	#define SAMP_FUNC_SETCURSORMODE             0x09BD30	// CGame::SetCursorMode
	#define SAMP_FUNC_GAMETEXT                  0x09C2C0	// CGame::DisplayGameText
	#define SAMP_FUNC_TOGGLEHUD                 0x09D310	// CGame::EnableHUD
	#define SAMP_FUNC_SAY                       0x0057F0	// CLocalPlayer::Chat
	#define SAMP_FUNC_REQUEST_CLASS             0x0056A0	// CLocalPlayer::RequestClass
	#define SAMP_FUNC_REQUEST_SPAWN             0x003EC0	// CLocalPlayer::RequestSpawn
	#define SAMP_FUNC_SPAWN                     0x003AD0	// CLocalPlayer::Spawn
	#define SAMP_FUNC_GETPLAYERNAME             0x013CE0	// CPlayerPool::GetName
	#define SAMP_FUNC_DEATHLIST_ADD             0x066930	// CDeathWindow::AddEntry
#elif SAMP_VERSION == SAMP_037_R3_1
	// Global object pointers (samp.dll + offset -> pointer)
	#define SAMP_INFO_OFFSET                    0x26E8DC	// CNetGame::RefNetGame
	#define SAMP_CHAT_INFO_OFFSET               0x26E8C8	// CChat::RefChat
	#define SAMP_CHAT_INPUT_INFO_OFFSET         0x26E8CC	// CInput::RefInputBox
	#define SAMP_DIALOG_INFO_OFFSET             0x26E898	// CDialog::RefDialog
	#define SAMP_KILL_INFO_OFFSET               0x26E8D0	// CDeathWindow::RefDeathWindow
	#define SAMP_SCOREBOARD_INFO_OFFSET         0x26E894	// CScoreboard::RefScoreboard
	#define SAMP_MISC_INFO_OFFSET               0x26E8F4	// CGame::RefGame
	#define SAMP_CHAT_BUBBLE_INFO_OFFSET        0x26E8C0	// CChatBubble::RefChatBubble
	#define SAMP_SPAWNSCREEN_INFO_OFFSET        0x26E8D8	// CSpawnScreen::RefSpawnScreen
	#define SAMP_AUDIOSTREAM_INFO_OFFSET        0x26E8D4	// CAudioStream::RefAudioStream
	#define SAMP_FONTRENDERER_INFO_OFFSET       0x26E8E4	// CFonts::RefFontRenderer
	#define SAMP_LABEL_INFO_OFFSET              0x26E8A4	// CLabel::RefLabel
	#define SAMP_CONFIG_INFO_OFFSET             0x26E8C4	// CConfig::RefConfig
	#define SAMP_HELPDIALOG_INFO_OFFSET         0x26E8BC	// CHelpDialog::RefHelpDialog
	#define SAMP_NETSTATS_INFO_OFFSET           0x26E8B4	// CNetStats::RefNetStats
	#define SAMP_SRVNETSTATS_INFO_OFFSET        0x26E8B8	// CSrvNetStats::RefServerNetStatistics
	#define SAMP_PLAYERTAGS_INFO_OFFSET         0x26E890	// CPlayerTags::RefPlayerTags
	#define SAMP_TEXTDRAWSELECT_INFO_OFFSET     0x26E8B0	// CTextDrawSelection::RefTextDrawSelection
	#define SAMP_OBJECTSELECT_INFO_OFFSET       0x26E8AC	// CObjectSelection::RefObjectSelection
	#define SAMP_OBJECTEDIT_INFO_OFFSET         0x26E8A8	// CObjectEdit::RefObjectEdit
	#define SAMP_LICENSEPLATE_INFO_OFFSET       0x26E8E8	// CLicensePlate::RefLicensePlateManager
	#define SAMP_MATERIALTEXT_INFO_OFFSET       0x26E8EC	// CObjectMaterialText::RefObjectMaterialTextManager
	#define SAMP_SETTINGS_OFFSET                0x26DD30	// Settings::RefSettings
	#define SAMP_D3DDEVICE_OFFSET               0x26E888	// GUI::RefDevice
	#define SAMP_ONFOOT_SENDRATE_OFFSET         0x0FE0A8	// CLocalPlayer::RefOnfootSendrate
	#define SAMP_INCAR_SENDRATE_OFFSET          0x0FE0AC	// CLocalPlayer::RefIncarSendrate
	#define SAMP_FIRING_SENDRATE_OFFSET         0x0FE0B0	// CLocalPlayer::RefFiringSendrate
	#define SAMP_SEND_MULTIPLIER_OFFSET         0x0FE0B4	// CLocalPlayer::RefSendMultiplier
	// Functions
	#define SAMP_FUNC_ADDTOCHATWND              0x067460	// CChat::AddEntry
	#define SAMP_FUNC_ADDCHATMESSAGE            0x0679F0	// CChat::AddMessage
	#define SAMP_FUNC_ADDCLIENTCMD              0x069000	// CInput::AddCommand
	#define SAMP_FUNC_SENDINPUT                 0x069190	// CInput::Send
	#define SAMP_FUNC_OPENINPUT                 0x068D10	// CInput::Open
	#define SAMP_FUNC_CLOSEINPUT                0x068E10	// CInput::Close
	#define SAMP_FUNC_RESTARTGAME               0x00A1E0	// CNetGame::ShutdownForRestart
	#define SAMP_FUNC_DIALOG_SHOW               0x06F8C0	// CDialog::Show
	#define SAMP_FUNC_DIALOG_CLOSE              0x06FF40	// CDialog::Close
	#define SAMP_FUNC_SCOREBOARD_ENABLE         0x06EC80	// CScoreboard::Enable
	#define SAMP_FUNC_SETCURSORMODE             0x09FFE0	// CGame::SetCursorMode
	#define SAMP_FUNC_GAMETEXT                  0x0A05D0	// CGame::DisplayGameText
	#define SAMP_FUNC_TOGGLEHUD                 0x0A1680	// CGame::EnableHUD
	#define SAMP_FUNC_SAY                       0x005820	// CLocalPlayer::Chat
	#define SAMP_FUNC_REQUEST_CLASS             0x0056E0	// CLocalPlayer::RequestClass
	#define SAMP_FUNC_REQUEST_SPAWN             0x003ED0	// CLocalPlayer::RequestSpawn
	#define SAMP_FUNC_SPAWN                     0x003AD0	// CLocalPlayer::Spawn
	#define SAMP_FUNC_GETPLAYERNAME             0x016F00	// CPlayerPool::GetName
	#define SAMP_FUNC_DEATHLIST_ADD             0x069E60	// CDeathWindow::AddEntry
#elif SAMP_VERSION == SAMP_037_R5_1
	// Global object pointers (samp.dll + offset -> pointer)
	#define SAMP_INFO_OFFSET                    0x26EB94	// CNetGame::RefNetGame
	#define SAMP_CHAT_INFO_OFFSET               0x26EB80	// CChat::RefChat
	#define SAMP_CHAT_INPUT_INFO_OFFSET         0x26EB84	// CInput::RefInputBox
	#define SAMP_DIALOG_INFO_OFFSET             0x26EB50	// CDialog::RefDialog
	#define SAMP_KILL_INFO_OFFSET               0x26EB88	// CDeathWindow::RefDeathWindow
	#define SAMP_SCOREBOARD_INFO_OFFSET         0x26EB4C	// CScoreboard::RefScoreboard
	#define SAMP_MISC_INFO_OFFSET               0x26EBAC	// CGame::RefGame
	#define SAMP_CHAT_BUBBLE_INFO_OFFSET        0x26EB78	// CChatBubble::RefChatBubble
	#define SAMP_SPAWNSCREEN_INFO_OFFSET        0x26EB90	// CSpawnScreen::RefSpawnScreen
	#define SAMP_AUDIOSTREAM_INFO_OFFSET        0x26EB8C	// CAudioStream::RefAudioStream
	#define SAMP_FONTRENDERER_INFO_OFFSET       0x26EB9C	// CFonts::RefFontRenderer
	#define SAMP_LABEL_INFO_OFFSET              0x26EB5C	// CLabel::RefLabel
	#define SAMP_CONFIG_INFO_OFFSET             0x26EB7C	// CConfig::RefConfig
	#define SAMP_HELPDIALOG_INFO_OFFSET         0x26EB74	// CHelpDialog::RefHelpDialog
	#define SAMP_NETSTATS_INFO_OFFSET           0x26EB6C	// CNetStats::RefNetStats
	#define SAMP_SRVNETSTATS_INFO_OFFSET        0x26EB70	// CSrvNetStats::RefServerNetStatistics
	#define SAMP_PLAYERTAGS_INFO_OFFSET         0x26EB48	// CPlayerTags::RefPlayerTags
	#define SAMP_TEXTDRAWSELECT_INFO_OFFSET     0x26EB68	// CTextDrawSelection::RefTextDrawSelection
	#define SAMP_OBJECTSELECT_INFO_OFFSET       0x26EB64	// CObjectSelection::RefObjectSelection
	#define SAMP_OBJECTEDIT_INFO_OFFSET         0x26EB60	// CObjectEdit::RefObjectEdit
	#define SAMP_LICENSEPLATE_INFO_OFFSET       0x26EBA0	// CLicensePlate::RefLicensePlateManager
	#define SAMP_MATERIALTEXT_INFO_OFFSET       0x26EBA4	// CObjectMaterialText::RefObjectMaterialTextManager
	#define SAMP_SETTINGS_OFFSET                0x26DFE8	// Settings::RefSettings
	#define SAMP_D3DDEVICE_OFFSET               0x26EB40	// GUI::RefDevice
	#define SAMP_ONFOOT_SENDRATE_OFFSET         0x0FE0A8	// CLocalPlayer::RefOnfootSendrate
	#define SAMP_INCAR_SENDRATE_OFFSET          0x0FE0AC	// CLocalPlayer::RefIncarSendrate
	#define SAMP_FIRING_SENDRATE_OFFSET         0x0FE0B0	// CLocalPlayer::RefFiringSendrate
	#define SAMP_SEND_MULTIPLIER_OFFSET         0x0FE0B4	// CLocalPlayer::RefSendMultiplier
	// Functions
	#define SAMP_FUNC_ADDTOCHATWND              0x067BE0	// CChat::AddEntry
	#define SAMP_FUNC_ADDCHATMESSAGE            0x068170	// CChat::AddMessage
	#define SAMP_FUNC_ADDCLIENTCMD              0x069770	// CInput::AddCommand
	#define SAMP_FUNC_SENDINPUT                 0x069900	// CInput::Send
	#define SAMP_FUNC_OPENINPUT                 0x069480	// CInput::Open
	#define SAMP_FUNC_CLOSEINPUT                0x069580	// CInput::Close
	#define SAMP_FUNC_RESTARTGAME               0x00A540	// CNetGame::ShutdownForRestart
	#define SAMP_FUNC_DIALOG_SHOW               0x06FFB0	// CDialog::Show
	#define SAMP_FUNC_DIALOG_CLOSE              0x070630	// CDialog::Close
	#define SAMP_FUNC_SCOREBOARD_ENABLE         0x06F3D0	// CScoreboard::Enable
	#define SAMP_FUNC_SETCURSORMODE             0x0A06F0	// CGame::SetCursorMode
	#define SAMP_FUNC_GAMETEXT                  0x0A0CE0	// CGame::DisplayGameText
	#define SAMP_FUNC_TOGGLEHUD                 0x0A1DB0	// CGame::EnableHUD
	#define SAMP_FUNC_SAY                       0x005A10	// CLocalPlayer::Chat
	#define SAMP_FUNC_REQUEST_CLASS             0x0058D0	// CLocalPlayer::RequestClass
	#define SAMP_FUNC_REQUEST_SPAWN             0x004060	// CLocalPlayer::RequestSpawn
	#define SAMP_FUNC_SPAWN                     0x003C20	// CLocalPlayer::Spawn
	#define SAMP_FUNC_GETPLAYERNAME             0x0175C0	// CPlayerPool::GetName
	#define SAMP_FUNC_DEATHLIST_ADD             0x06A5D0	// CDeathWindow::AddEntry
#elif SAMP_VERSION == SAMP_03DL_R1
	// Global object pointers (samp.dll + offset -> pointer)
	#define SAMP_INFO_OFFSET                    0x2ACA24	// CNetGame::RefNetGame
	#define SAMP_CHAT_INFO_OFFSET               0x2ACA10	// CChat::RefChat
	#define SAMP_CHAT_INPUT_INFO_OFFSET         0x2ACA14	// CInput::RefInputBox
	#define SAMP_DIALOG_INFO_OFFSET             0x2AC9E0	// CDialog::RefDialog
	// SAMP_KILL_INFO_OFFSET: not verified for this version in SAMP-API
	#define SAMP_SCOREBOARD_INFO_OFFSET         0x2AC9DC	// CScoreboard::RefScoreboard
	#define SAMP_MISC_INFO_OFFSET               0x2ACA3C	// CGame::RefGame
	#define SAMP_CHAT_BUBBLE_INFO_OFFSET        0x2ACA08	// CChatBubble::RefChatBubble
	#define SAMP_SPAWNSCREEN_INFO_OFFSET        0x2ACA20	// CSpawnScreen::RefSpawnScreen
	#define SAMP_AUDIOSTREAM_INFO_OFFSET        0x2ACA1C	// CAudioStream::RefAudioStream
	#define SAMP_FONTRENDERER_INFO_OFFSET       0x2ACA2C	// CFonts::RefFontRenderer
	#define SAMP_LABEL_INFO_OFFSET              0x2AC9EC	// CLabel::RefLabel
	#define SAMP_CONFIG_INFO_OFFSET             0x2ACA0C	// CConfig::RefConfig
	#define SAMP_HELPDIALOG_INFO_OFFSET         0x2ACA04	// CHelpDialog::RefHelpDialog
	#define SAMP_NETSTATS_INFO_OFFSET           0x2AC9FC	// CNetStats::RefNetStats
	#define SAMP_SRVNETSTATS_INFO_OFFSET        0x2ACA00	// CSrvNetStats::RefServerNetStatistics
	#define SAMP_PLAYERTAGS_INFO_OFFSET         0x2AC9D8	// CPlayerTags::RefPlayerTags
	#define SAMP_TEXTDRAWSELECT_INFO_OFFSET     0x2AC9F8	// CTextDrawSelection::RefTextDrawSelection
	#define SAMP_OBJECTSELECT_INFO_OFFSET       0x2AC9F4	// CObjectSelection::RefObjectSelection
	#define SAMP_OBJECTEDIT_INFO_OFFSET         0x2AC9F0	// CObjectEdit::RefObjectEdit
	#define SAMP_LICENSEPLATE_INFO_OFFSET       0x2ACA30	// CLicensePlate::RefLicensePlateManager
	#define SAMP_MATERIALTEXT_INFO_OFFSET       0x2ACA34	// CObjectMaterialText::RefObjectMaterialTextManager
	#define SAMP_SETTINGS_OFFSET                0x2ABE78	// Settings::RefSettings
	#define SAMP_D3DDEVICE_OFFSET               0x2AC9D0	// GUI::RefDevice
	#define SAMP_ONFOOT_SENDRATE_OFFSET         0x13C0A8	// CLocalPlayer::RefOnfootSendrate
	#define SAMP_INCAR_SENDRATE_OFFSET          0x13C0AC	// CLocalPlayer::RefIncarSendrate
	#define SAMP_FIRING_SENDRATE_OFFSET         0x13C0B0	// CLocalPlayer::RefFiringSendrate
	#define SAMP_SEND_MULTIPLIER_OFFSET         0x13C0B4	// CLocalPlayer::RefSendMultiplier
	// Functions
	#define SAMP_FUNC_ADDTOCHATWND              0x067650	// CChat::AddEntry
	#define SAMP_FUNC_ADDCHATMESSAGE            0x067BE0	// CChat::AddMessage
	#define SAMP_FUNC_ADDCLIENTCMD              0x0691B0	// CInput::AddCommand
	#define SAMP_FUNC_SENDINPUT                 0x069340	// CInput::Send
	#define SAMP_FUNC_OPENINPUT                 0x068EC0	// CInput::Open
	#define SAMP_FUNC_CLOSEINPUT                0x068FC0	// CInput::Close
	#define SAMP_FUNC_RESTARTGAME               0x00A230	// CNetGame::ShutdownForRestart
	#define SAMP_FUNC_DIALOG_SHOW               0x06FA50	// CDialog::Show
	#define SAMP_FUNC_DIALOG_CLOSE              0x0700D0	// CDialog::Close
	#define SAMP_FUNC_SCOREBOARD_ENABLE         0x06EE10	// CScoreboard::Enable
	#define SAMP_FUNC_SETCURSORMODE             0x0A0530	// CGame::SetCursorMode
	#define SAMP_FUNC_GAMETEXT                  0x0A0B20	// CGame::DisplayGameText
	#define SAMP_FUNC_TOGGLEHUD                 0x0A1BD0	// CGame::EnableHUD
	#define SAMP_FUNC_SAY                       0x005860	// CLocalPlayer::Chat
	#define SAMP_FUNC_REQUEST_CLASS             0x005720	// CLocalPlayer::RequestClass
	#define SAMP_FUNC_REQUEST_SPAWN             0x003F40	// CLocalPlayer::RequestSpawn
	#define SAMP_FUNC_SPAWN                     0x003B20	// CLocalPlayer::Spawn
	#define SAMP_FUNC_GETPLAYERNAME             0x0170D0	// CPlayerPool::GetName
	// SAMP_FUNC_DEATHLIST_ADD: not verified for this version in SAMP-API
#else
	#error "Unknown SAMP_VERSION"
#endif
