#pragma once

#include <unordered_map>


template <typename K, typename V>
class HashMap
{
private:
	std::unordered_map<K, V> m_table;

public:
	void put(const K& key, const V& value)
	{
		m_table[key] = value;

	}

	V get(const K& key) const
	{
		 return m_table.at(key);
	}

	bool containsKey(const K& key) const
	{
		return m_table.find(key) != m_table.end();
	}
};