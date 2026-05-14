#ifndef GW2_CHAT
#define GW2_CHAT
#ifdef __cplusplus
extern "C" {
#endif
#define GW2_CHAT_SIGNATURE 0x67770263
#define GW2_CHAT_EVENT "EV_CHAT:Message"
#include <stdint.h>

typedef enum {
  Error = 0,
  Guild,
  GuildMotD,
  Local,
  Map,
  Party,
  Squad,
  SquadMessage,
  SquadBroadcast,
  TeamPvP,
  TeamWvW,
  Whisper,
  Emote,
  EmoteCustom
} MessageType;
typedef enum {
  None = 0,

  Guild_IsRepresented = 1 << 0,

  Local_IsFromMentor = 1 << 2,

  Map_IsFromMentor = Local_IsFromMentor,

  Squad_IsFromCommander = 1 << 1,

  Party_IsFromCommander = Squad_IsFromCommander,

  SquadMessage_IsBroadcast = 1 << 3,

  Whisper_IsFromMe = 1 << 4,
} MetadataFlags;
typedef enum {
  Map_EternalBattlegrounds,
  Map_GreenAlpineBorderlands,
  Map_BlueAlpineBorderlands,
  Map_ObsidianSanctum,
  Map_EdgeOfTheMists,
  Map_RedDesertBorderlands,
  Map_ArmisitceBastion,
  Map_Unidentified
} MapIdentifier;
typedef enum {
  Emote_Barbecue,
  Emote_Beckon,
  Emote_Bless,
  Emote_Boogie,
  Emote_Blowkiss,
  Emote_Bow,
  Emote_Breakdance,
  Emote_Channel,
  Emote_Cheer,
  Emote_Cower,
  Emote_Crabdance,
  Emote_Crossarms,
  Emote_Cry,
  Emote_Dance,
  Emote_Drink,
  Emote_Facepalm,
  Emote_Geargrind,
  Emote_Heroic,
  Emote_Hiss,
  Emote_Kneel,
  Emote_Laugh,
  Emote_Magicjuggle,
  Emote_Magictrick,
  Emote_No,
  Emote_Paper,
  Emote_Petalthrow,
  Emote_Playdead,
  Emote_Point,
  Emote_Ponder,
  Emote_Posecover,
  Emote_PoseHeart,
  Emote_Posehigh,
  Emote_Poselow,
  Emote_PosePeace,
  Emote_PoseSassy,
  Emote_PoseShy,
  Emote_Posetwist,
  Emote_Possessed,
  Emote_Rock,
  Emote_Rockout,
  Emote_Sad,
  Emote_Salute,
  Emote_Scissors,
  Emote_Serve,
  Emote_Shiver,
  Emote_Shiverplus,
  Emote_Shocked,
  Emote_Shrug,
  Emote_Shuffle,
  Emote_Sipcoffee,
  Emote_Sit,
  Emote_Sleep,
  Emote_Step,
  Emote_Stretch,
  Emote_Surprised,
  Emote_Talk,
  Emote_Thanks,
  Emote_Threaten,
  Emote_Thumbsdown,
  Emote_Thumbsup,
  Emote_Unleash,
  Emote_Wave,
  Emote_Yes,
  Emote_Unidentified,
} EmoteType;
typedef char *StringUTF8; // null-terminated, UTF-8 encoded string
typedef struct {
  uint32_t Data1;
  uint16_t Data2;
  uint16_t Data3;
  uint8_t Data4[8];
} GloballyUniqueIdentifier; // windows GUID
typedef struct {
  uint32_t Low;
  uint32_t High;
} Timestamp; // windows FILETIME

typedef struct {
  GloballyUniqueIdentifier Account;
  StringUTF8 CharacterName;
  StringUTF8 AccountName; // nullptr if unavailable
  StringUTF8 Content;
} GenericMessage;
typedef struct {
  GenericMessage Base; // c-style inheritance
  MapIdentifier Map;
} WvWTeamMessage;
typedef struct {
  StringUTF8 CharacterName;
  StringUTF8 ActionTaken;
} CustomEmoteMessage;
typedef struct {
  StringUTF8 CharacterName;
  EmoteType ActionTaken;
} EmoteMessage;
typedef struct {
  GenericMessage Base; // c-style inheritance
  uint32_t GuildIndex;
} GuildMessage;
typedef struct {
  StringUTF8 Content;
  uint32_t GuildIndex;
} GuildMessageOfTheDay;

typedef struct {
  Timestamp DateTime;
  MessageType Type;
  MetadataFlags Flags; // according to Type
  union {              // according to Type
    GuildMessage Guild;
    GuildMessageOfTheDay GuildMotD;
    GenericMessage Local;
    GenericMessage Map;
    GenericMessage Party;
    GenericMessage Squad;
    StringUTF8 SquadMessage;
    GenericMessage TeamPvP;
    WvWTeamMessage TeamWvW;
    GenericMessage Whisper;
    EmoteMessage Emote;
    CustomEmoteMessage EmoteCustom;
  };
} Message;

#ifdef __cplusplus
}
#endif
#endif
