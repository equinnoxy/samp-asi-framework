/*
	SA:MP ASI Framework
	SA:MP client version (found at runtime) + samp.dll offsets.
	Offsets source: https://github.com/BlastHackNet/SAMP-API
*/

#pragma once

#include <windows.h>

// SampVersion() values
#define SAMP_037_R1		1
#define SAMP_037_R3_1	2
#define SAMP_037_R5_1	3
#define SAMP_03DL_R1	4

// Version of a loaded samp.dll by its entry point, 0 = not one we have offsets for.
inline int SampVersionOf(HMODULE samp)
{
	const BYTE *base = (const BYTE *) samp;
	const IMAGE_NT_HEADERS *nt = (const IMAGE_NT_HEADERS *) (base + ((const IMAGE_DOS_HEADER *) base)->e_lfanew);
	switch (nt->OptionalHeader.AddressOfEntryPoint)
	{
		case 0x31DF13: return SAMP_037_R1;
		case 0xCC4D0: return SAMP_037_R3_1;
		case 0xCBC90: return SAMP_037_R5_1;
		case 0xFDB60: return SAMP_03DL_R1;
	}
	return 0;
}

inline int g_sampVersion = 0;	// use SampVersion()

// Version of the game's samp.dll, 0 = not loaded yet or unknown.
inline int SampVersion()
{
	if (!g_sampVersion)
		if (HMODULE samp = GetModuleHandleA("samp.dll"))
			g_sampVersion = SampVersionOf(samp);
	return g_sampVersion;
}

// One number per client version, converts to the running client's. 0 = version unknown, or not known for that version.
struct SampOffset
{
	DWORD r1, r3, r5, dl;

	operator DWORD() const
	{
		switch (SampVersion())
		{
			case SAMP_037_R1: return r1;
			case SAMP_037_R3_1: return r3;
			case SAMP_037_R5_1: return r5;
			case SAMP_03DL_R1: return dl;
		}
		return 0;
	}
};

//                                                           R1     R3-1     R5-1       DL
// Global object pointers (samp.dll + offset -> pointer)
inline constexpr SampOffset SAMP_INFO_OFFSET                  { 0x21A0F8, 0x26E8DC, 0x26EB94, 0x2ACA24 };	// CNetGame::RefNetGame
inline constexpr SampOffset SAMP_CHAT_INFO_OFFSET             { 0x21A0E4, 0x26E8C8, 0x26EB80, 0x2ACA10 };	// CChat::RefChat
inline constexpr SampOffset SAMP_CHAT_INPUT_INFO_OFFSET       { 0x21A0E8, 0x26E8CC, 0x26EB84, 0x2ACA14 };	// CInput::RefInputBox
inline constexpr SampOffset SAMP_DIALOG_INFO_OFFSET           { 0x21A0B8, 0x26E898, 0x26EB50, 0x2AC9E0 };	// CDialog::RefDialog
inline constexpr SampOffset SAMP_KILL_INFO_OFFSET             { 0x21A0EC, 0x26E8D0, 0x26EB88,        0 };	// CDeathWindow::RefDeathWindow (DL: not verified in SAMP-API)
inline constexpr SampOffset SAMP_SCOREBOARD_INFO_OFFSET       { 0x21A0B4, 0x26E894, 0x26EB4C, 0x2AC9DC };	// CScoreboard::RefScoreboard
inline constexpr SampOffset SAMP_MISC_INFO_OFFSET             { 0x21A10C, 0x26E8F4, 0x26EBAC, 0x2ACA3C };	// CGame::RefGame
inline constexpr SampOffset SAMP_CHAT_BUBBLE_INFO_OFFSET      { 0x21A0DC, 0x26E8C0, 0x26EB78, 0x2ACA08 };	// CChatBubble::RefChatBubble
inline constexpr SampOffset SAMP_SPAWNSCREEN_INFO_OFFSET      { 0x21A0F4, 0x26E8D8, 0x26EB90, 0x2ACA20 };	// CSpawnScreen::RefSpawnScreen
inline constexpr SampOffset SAMP_AUDIOSTREAM_INFO_OFFSET      { 0x21A0F0, 0x26E8D4, 0x26EB8C, 0x2ACA1C };	// CAudioStream::RefAudioStream
inline constexpr SampOffset SAMP_FONTRENDERER_INFO_OFFSET     { 0x21A0FC, 0x26E8E4, 0x26EB9C, 0x2ACA2C };	// CFonts::RefFontRenderer
inline constexpr SampOffset SAMP_LABEL_INFO_OFFSET            { 0x21A0C0, 0x26E8A4, 0x26EB5C, 0x2AC9EC };	// CLabel::RefLabel
inline constexpr SampOffset SAMP_CONFIG_INFO_OFFSET           { 0x21A0E0, 0x26E8C4, 0x26EB7C, 0x2ACA0C };	// CConfig::RefConfig
inline constexpr SampOffset SAMP_HELPDIALOG_INFO_OFFSET       { 0x21A0D8, 0x26E8BC, 0x26EB74, 0x2ACA04 };	// CHelpDialog::RefHelpDialog
inline constexpr SampOffset SAMP_NETSTATS_INFO_OFFSET         { 0x21A0D0, 0x26E8B4, 0x26EB6C, 0x2AC9FC };	// CNetStats::RefNetStats
inline constexpr SampOffset SAMP_SRVNETSTATS_INFO_OFFSET      { 0x21A0D4, 0x26E8B8, 0x26EB70, 0x2ACA00 };	// CSrvNetStats::RefServerNetStatistics
inline constexpr SampOffset SAMP_PLAYERTAGS_INFO_OFFSET       { 0x21A0B0, 0x26E890, 0x26EB48, 0x2AC9D8 };	// CPlayerTags::RefPlayerTags
inline constexpr SampOffset SAMP_TEXTDRAWSELECT_INFO_OFFSET   { 0x21A0CC, 0x26E8B0, 0x26EB68, 0x2AC9F8 };	// CTextDrawSelection::RefTextDrawSelection
inline constexpr SampOffset SAMP_OBJECTSELECT_INFO_OFFSET     { 0x21A0C8, 0x26E8AC, 0x26EB64, 0x2AC9F4 };	// CObjectSelection::RefObjectSelection
inline constexpr SampOffset SAMP_OBJECTEDIT_INFO_OFFSET       { 0x21A0C4, 0x26E8A8, 0x26EB60, 0x2AC9F0 };	// CObjectEdit::RefObjectEdit
inline constexpr SampOffset SAMP_LICENSEPLATE_INFO_OFFSET     { 0x21A100, 0x26E8E8, 0x26EBA0, 0x2ACA30 };	// CLicensePlate::RefLicensePlateManager
inline constexpr SampOffset SAMP_MATERIALTEXT_INFO_OFFSET     { 0x21A104, 0x26E8EC, 0x26EBA4, 0x2ACA34 };	// CObjectMaterialText::RefObjectMaterialTextManager
inline constexpr SampOffset SAMP_SETTINGS_OFFSET              { 0x219760, 0x26DD30, 0x26DFE8, 0x2ABE78 };	// Settings::RefSettings
inline constexpr SampOffset SAMP_D3DDEVICE_OFFSET             { 0x21A0A8, 0x26E888, 0x26EB40, 0x2AC9D0 };	// GUI::RefDevice
inline constexpr SampOffset SAMP_ONFOOT_SENDRATE_OFFSET       { 0x0EC0A8, 0x0FE0A8, 0x0FE0A8, 0x13C0A8 };	// CLocalPlayer::RefOnfootSendrate
inline constexpr SampOffset SAMP_INCAR_SENDRATE_OFFSET        { 0x0EC0AC, 0x0FE0AC, 0x0FE0AC, 0x13C0AC };	// CLocalPlayer::RefIncarSendrate
inline constexpr SampOffset SAMP_FIRING_SENDRATE_OFFSET       { 0x0EC0B0, 0x0FE0B0, 0x0FE0B0, 0x13C0B0 };	// CLocalPlayer::RefFiringSendrate
inline constexpr SampOffset SAMP_SEND_MULTIPLIER_OFFSET       { 0x0EC0B4, 0x0FE0B4, 0x0FE0B4, 0x13C0B4 };	// CLocalPlayer::RefSendMultiplier

// Functions
inline constexpr SampOffset SAMP_FUNC_ADDTOCHATWND            { 0x064010, 0x067460, 0x067BE0, 0x067650 };	// CChat::AddEntry
inline constexpr SampOffset SAMP_FUNC_ADDCHATMESSAGE          { 0x0645A0, 0x0679F0, 0x068170, 0x067BE0 };	// CChat::AddMessage
inline constexpr SampOffset SAMP_FUNC_ADDCLIENTCMD            { 0x065AD0, 0x069000, 0x069770, 0x0691B0 };	// CInput::AddCommand
inline constexpr SampOffset SAMP_FUNC_SENDINPUT               { 0x065C60, 0x069190, 0x069900, 0x069340 };	// CInput::Send
inline constexpr SampOffset SAMP_FUNC_OPENINPUT               { 0x0657E0, 0x068D10, 0x069480, 0x068EC0 };	// CInput::Open
inline constexpr SampOffset SAMP_FUNC_CLOSEINPUT              { 0x0658E0, 0x068E10, 0x069580, 0x068FC0 };	// CInput::Close
inline constexpr SampOffset SAMP_FUNC_RESTARTGAME             { 0x00A060, 0x00A1E0, 0x00A540, 0x00A230 };	// CNetGame::ShutdownForRestart
inline constexpr SampOffset SAMP_FUNC_DIALOG_SHOW             { 0x06B9C0, 0x06F8C0, 0x06FFB0, 0x06FA50 };	// CDialog::Show
inline constexpr SampOffset SAMP_FUNC_DIALOG_CLOSE            { 0x06C040, 0x06FF40, 0x070630, 0x0700D0 };	// CDialog::Close
inline constexpr SampOffset SAMP_FUNC_SCOREBOARD_ENABLE       { 0x06AD30, 0x06EC80, 0x06F3D0, 0x06EE10 };	// CScoreboard::Enable
inline constexpr SampOffset SAMP_FUNC_SETCURSORMODE           { 0x09BD30, 0x09FFE0, 0x0A06F0, 0x0A0530 };	// CGame::SetCursorMode
inline constexpr SampOffset SAMP_FUNC_GAMETEXT                { 0x09C2C0, 0x0A05D0, 0x0A0CE0, 0x0A0B20 };	// CGame::DisplayGameText
inline constexpr SampOffset SAMP_FUNC_TOGGLEHUD               { 0x09D310, 0x0A1680, 0x0A1DB0, 0x0A1BD0 };	// CGame::EnableHUD
inline constexpr SampOffset SAMP_FUNC_SAY                     { 0x0057F0, 0x005820, 0x005A10, 0x005860 };	// CLocalPlayer::Chat
inline constexpr SampOffset SAMP_FUNC_REQUEST_CLASS           { 0x0056A0, 0x0056E0, 0x0058D0, 0x005720 };	// CLocalPlayer::RequestClass
inline constexpr SampOffset SAMP_FUNC_REQUEST_SPAWN           { 0x003EC0, 0x003ED0, 0x004060, 0x003F40 };	// CLocalPlayer::RequestSpawn
inline constexpr SampOffset SAMP_FUNC_SPAWN                   { 0x003AD0, 0x003AD0, 0x003C20, 0x003B20 };	// CLocalPlayer::Spawn
inline constexpr SampOffset SAMP_FUNC_GETPLAYERNAME           { 0x013CE0, 0x016F00, 0x0175C0, 0x0170D0 };	// CPlayerPool::GetName
inline constexpr SampOffset SAMP_FUNC_DEATHLIST_ADD           { 0x066930, 0x069E60, 0x06A5D0,        0 };	// CDeathWindow::AddEntry (DL: not verified in SAMP-API)

// Fields in structs of samp_structs.h that are mapped for R1 only (checked in samp.dll R1, R5-1 and DL)
inline constexpr SampOffset SAMP_LOCAL_PLAYER_PED             {      0x0,      0x0,    0x104,      0x0 };	// CLocalPlayer::m_pPed
inline constexpr SampOffset SAMP_REMOTE_PLAYER_PED            {      0x0,      0x0,    0x1DD,      0x4 };	// CRemotePlayer::m_pPed (stRemotePlayer::pPlayerData + this)
