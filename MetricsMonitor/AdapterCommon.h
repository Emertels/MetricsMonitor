#pragma once
#include "Common.h"

//Store information for a network connection
struct NetWorkConection
{
	int index{};			//Index of this connection in MIB_IFTABLE
	string description;		//Network description (retrieved from GetAdapterInfo)
	string description_2;	//Network description (retrieved from GetIfTable)
	unsigned int in_bytes;	//Initial bytes received
	unsigned int out_bytes;	//Initial bytes sent
	wstring ip_address{ L"-.-.-.-" };	//IP address
	wstring subnet_mask{ L"-.-.-.-" };	//Subnet mask
	wstring default_gateway{ L"-.-.-.-" };	//Default gateway
};

class CAdapterCommon
{
public:
	CAdapterCommon();
	~CAdapterCommon();

	//Get network connection list and populate description, IP address, subnet mask, and default gateway
	static void GetAdapterInfo(vector<NetWorkConection>& adapters);

	//Refresh IP address, subnet mask, and default gateway info in the network connection list
	static void RefreshIpAddress(vector<NetWorkConection>& adapters);

	//Get MIB_IFTABLE index and initial received/sent bytes for each connection in the network list
	static void GetIfTableInfo(vector<NetWorkConection>& adapters, MIB_IFTABLE* pIfTable);

	//Directly add all connections from MIB_IFTABLE to the adapters container
	static void GetAllIfTableInfo(vector<NetWorkConection>& adapters, MIB_IFTABLE* pIfTable);
private:
	//Check whether a network connection description exists in IfTable and return its index, or -1 if not found
	static int FindConnectionInIfTable(string connection, MIB_IFTABLE* pIfTable);

	//Check whether a network connection description exists in IfTable and return its index, or -1 if not found. Partial match only
	static int FindConnectionInIfTableFuzzy(string connection, MIB_IFTABLE* pIfTable);
};

