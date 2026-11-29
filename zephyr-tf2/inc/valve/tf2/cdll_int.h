#pragma once

#include "definitions.h"
#include "../../memory.h"
#include <string>
#include <unordered_map>
#include <mutex>

typedef enum {
	DPT_Int = 0,
	DPT_Float,
	DPT_Vector,
	DPT_VectorXY,
	DPT_String,
	DPT_Array,
	DPT_DataTable,
	DPT_NUMSendPropTypes
} SendPropType;

class RecvTable;
class RecvProp;
class CRecvDecoder;

// don't think this has changed from x86 to x64? shouldnt have at least
typedef void* (*CreateClientClassFn)(int entnum, int serialNum);
typedef void* (*CreateEventFn)();
class client_class;
inline e_class_ids resolve_class_id(client_class* cc);

class client_class {
public:
	CreateClientClassFn m_pCreateFn;
	CreateEventFn       m_pCreateEventFn;
	const char* m_pNetworkName;
	RecvTable* m_pRecvTable;
	client_class* m_pNext;
	int                 m_ClassID;

	e_class_ids         get_class() { return resolve_class_id(this); }
};

inline e_class_ids resolve_class_id(client_class* cc) {
	static std::unordered_map<std::string, int> by_name = [] {
		std::unordered_map<std::string, int> m;
		for (size_t i = 0; i < sizeof(g_class_id_names) / sizeof(g_class_id_names[0]); i++)
			m.emplace(g_class_id_names[i], static_cast<int>(i));
		return m;
	}();
	static std::unordered_map<client_class*, int> cache;
	static std::mutex lock;

	if (!cc || !cc->m_pNetworkName)
		return static_cast<e_class_ids>(0);

	std::lock_guard<std::mutex> guard(lock);
	auto hit = cache.find(cc);
	if (hit != cache.end())
		return static_cast<e_class_ids>(hit->second);

	auto it = by_name.find(cc->m_pNetworkName);
	const int id = it != by_name.end() ? it->second : -1;
	cache.emplace(cc, id);
	return static_cast<e_class_ids>(id);
}

class bf_write;

class c_hl_client {
public:
	client_class* get_all_classes();
	void          create_move(float sample_time, bool active);
	bool          write_cmd_to_buffer(bf_write* buf, int from, int to, bool is_new_cmd);
};

class DVariant {
public:
	DVariant() { m_Type = DPT_Float; }
	DVariant(float val) {
		m_Type = DPT_Float;
		m_Float = val;
	}

	union {
		float       m_Float;
		int         m_Int;
		const char* m_pString;
		void* m_pData; // For DataTables.
		float       m_Vector[3];
	};
	SendPropType m_Type;
};

class CRecvProxyData {
public:
	const RecvProp* m_pRecvProp; // The property it's receiving.
	DVariant        m_Value;     // The value given to you to store.
	int             m_iElement;  // Which array element you're getting.
	int             m_ObjectID;  // The object being referred to.
};

typedef void (*RecvVarProxyFn)(const CRecvProxyData* pData, void* pStruct, void* pOut);
typedef void (*ArrayLengthRecvProxyFn)(void* pStruct, int objectID, int currentArrayLength);
typedef void (*DataTableRecvVarProxyFn)(const RecvProp* pProp, void** pOut, void* pData, int objectID);

class RecvProp {
public:
	const char* m_pVarName;
	SendPropType            m_RecvType;
	int                     m_Flags;
	int                     m_StringBufferSize;
	bool                    m_bInsideArray;

	const void* m_pExtraData;

	RecvProp* m_pArrayProp;
	ArrayLengthRecvProxyFn  m_ArrayLengthProxy;

	RecvVarProxyFn          m_ProxyFn;
	DataTableRecvVarProxyFn m_DataTableProxyFn;

	RecvTable* m_pDataTable;
	int                     m_Offset;

	int                     m_ElementStride;
	int                     m_nElements;

	const char* m_pParentArrayPropName;
};

class RecvTable {
public:
	typedef RecvProp PropType;

	RecvProp* m_pProps;
	int              m_nProps;
	CRecvDecoder* m_pDecoder;
	const char* m_pNetTableName;

	bool             m_bInitialized;
	bool             m_bInMainList;
};

typedef struct player_info_s {
	// scoreboard information
	char name[MAX_PLAYER_NAME_LENGTH];
	// local server user ID, unique while server is running
	int  userID;
	// global unique player identifer
	char guid[SIGNED_GUID_LEN + 1];
	// friends identification number
	u32  friendsID;
	// friends name
	char friendsName[MAX_PLAYER_NAME_LENGTH];
	// true, if player is a bot controlled by game.dll
	bool fakeplayer;
	// true if player is the HLTV proxy
	bool ishltv;
	bool isreplay;
	u32  customFiles[4];
	u8   filesDownloaded;
} player_info_t;

class c_engine_client {
public:
	void             get_screen_size(int& w, int& h); // 5
	void             client_cmd(const char* input); // 7
	void             client_cmd_unrestricted(const char* input); // 114
	bool             get_player_info(int entidx, player_info_t* info); // 8
	int              get_local_player(); // 12
	float            plat_float_time(); // 14
	void             get_view_angles(QAngle& va); // 19
	void             set_view_angles(QAngle& va); // 20
	int              get_max_clients(); // 21
	// is not loading anymore but is connected
	bool             is_in_game(); // 26
	// is connected but still loading
	bool             is_connected(); // 27
	// returns the game's root directory
	const char* get_game_directory(); // 35
	const matrix4x4& world_to_screen_matrix(); // 36
	void*            get_net_channel_info();
};

//-----------------------------------------------------------------------------
// Purpose: The engine reports to the client DLL what stage it's entering so the DLL can latch events
//  and make sure that certain operations only happen during the right stages.
// The value for each stage goes up as you move through the frame so you can check ranges of values
//  and if new stages get added in-between, the range is still valid.
//-----------------------------------------------------------------------------
enum frame_stage {
	FRAME_UNDEFINED = -1, // (haven't run any frames yet)
	FRAME_START,
	// A network packet is being received
	FRAME_NET_UPDATE_START,
	// Data has been received and we're going to start calling PostDataUpdate
	FRAME_NET_UPDATE_POSTDATAUPDATE_START,
	// Data has been received and we've called PostDataUpdate on all data recipients
	FRAME_NET_UPDATE_POSTDATAUPDATE_END,
	// We've received all packets, we can now do interpolation, prediction, etc..
	FRAME_NET_UPDATE_END,

	// We're about to start rendering the scene
	FRAME_RENDER_START,
	// We've finished rendering the scene.
	FRAME_RENDER_END
};

// lol
class client_mode_shared {
public:
};