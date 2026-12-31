#pragma once
#include "CommonData.h"
#include <tuple>
#include <vector>
class CHistoryTrafficFile
{
public:
	CHistoryTrafficFile(const wstring& file_path);
	~CHistoryTrafficFile();

	void Save() const;
	void SaveTodayOnly() const;	// Only update the first line (lines count) and today's record (second line) to reduce I/O during frequent saves
	void Load();
	void LoadSize();			//Read file size only
	void Merge(const CHistoryTrafficFile& history_traffic, bool ignore_same_data = false);		//Merge another CHistoryTrafficFile object. If ignore_same_data is true, ignore items with the same date; otherwise sum traffic data for the same date
	void OnDateChanged();		//Called when the date changes; move today's record to history and create a new record for today
	size_t RemoveByDates(const std::vector<std::tuple<int, int, int>>& dates, bool& outClearedToday);

	const wstring& GetFilePath() const { return m_file_path; }
	const void SetFilePath(const wstring& file_path) { m_file_path = file_path; }
	
	// Get full traffic list (for statistics), returning a deque reference for compatibility with existing code
	deque<HistoryTraffic>& GetTraffics() { if (m_cache_dirty) UpdateCache(); return m_traffics_cache; }
	const deque<HistoryTraffic>& GetTraffics() const { if (m_cache_dirty) UpdateCache(); return m_traffics_cache; }
	
	// Get today's record (first entry)
	HistoryTraffic& GetTodayTraffic() { return m_today_traffic; }
	const HistoryTraffic& GetTodayTraffic() const { return m_today_traffic; }
	
	// Get history record list
	const list<HistoryTraffic>& GetHistoryTraffics() const { return m_history_traffics; }
	
	__int64 GetTodayUpTraffic() const { return m_today_up_traffic; }
	__int64 GetTodayDownTraffic() const { return m_today_down_traffic; }
	size_t Size() const { return m_size; }

private:
	void MormalizeData();		//Sort historical traffic data and merge identical entries
	bool IsTodayRecord() const;	//Check whether today's record date is correct
	void UpdateCache() const;	//Update cache (used for statistics feature)
	void WriteTrafficRecord(ofstream& file, const HistoryTraffic& traffic) const;	//Write a traffic record to file
	HistoryTraffic CreateTodayTraffic() const;	//Create today's record (dated today with 0 traffic)
	void InvalidateCache() const { m_cache_dirty = true; }	//Mark cache as stale

private:
	wstring m_file_path;
	HistoryTraffic m_today_traffic;        // Today's record (stored separately, updated frequently)
	list<HistoryTraffic> m_history_traffics;	// History record linked list (sorted by date descending)
	mutable deque<HistoryTraffic> m_traffics_cache;	// Cache: merged full list (used for statistics, updated on demand)
	mutable bool m_cache_dirty{ true };	// Whether the cache is stale (needs update)
	__int64 m_today_up_traffic{};	//Upload traffic used today
	__int64 m_today_down_traffic{};	//Download traffic used today
	size_t m_size{};				//Number of traffic data entries
};

