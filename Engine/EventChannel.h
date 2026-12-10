#pragma once
#include<algorithm>
#include<array>
#include<cstdint>
#include<functional>
#include<utility>
#include<vector>

using ListenerId = std::uint64_t;

/// <summary>
/// 指定した引数型を持つイベントのリスナー群を管理するクラス
/// </summary>
/// <typeparam name="...Args">指定する引数</typeparam>
template <typename... Args>
class EventChannel
{
public:
	//指定した引数型を持つコールバック
	using Callback = std::function<void(Args...)>;

	/// <summary>
	/// イベントを登録する
	/// </summary>
	/// <param name="callack">コールバック</param>
	/// <returns>イベントのID</returns>
	ListenerId Add(Callback callack);

	/// <summary>
	/// イベントを削除する
	/// </summary>
	/// <param name="id">削除するイベントのID</param>
	void Remove(ListenerId id);

	/// <summary>
	/// イベントを実行する
	/// </summary>
	/// <param name="...args">指定された引数型</param>
	void Invoke(Args... args);

	/// <summary>
	/// 全イベントを削除
	/// </summary>
	void RemoveAll();
private:
	struct Listner
	{
		ListenerId id;
		Callback callback;
	};

	std::vector<Listner> listeners_;
	ListenerId nextListnerId = 1;
};