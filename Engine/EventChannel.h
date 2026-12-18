#pragma once
#include<algorithm>
#include<array>
#include<cstdint>
#include<functional>
#include<utility>
#include<vector>

using ListenerId = std::uint64_t;
constexpr ListenerId InvalidListenerId = 0;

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
	/// <param name="callback">コールバック</param>
	/// <returns>イベントのID</returns>
	ListenerId Add(Callback callback)
	{
		if (!callback)return InvalidListenerId;

		listeners_.push_back(Listener{ nextListnerId_,std::move(callback) });
		nextListnerId_++;

	}

	/// <summary>
	/// イベントを削除する
	/// </summary>
	/// <param name="id">削除するイベントのID</param>
	void Remove(ListenerId id)
	{
		if (id == InvalidListenerId)return;

		listeners_.erase(
			std::remove_if(
				listeners_.begin(),
				listeners_.end(),
				[id](const Listener& listener) { return listener.id == id; }),
			listeners_.end()
		);
	}

	/// <summary>
	/// イベントを実行する
	/// </summary>
	/// <param name="...args">指定された引数型</param>
	void Invoke(Args... args)
	{
		std::vector<Listener> copy = listeners_;
		for (const Listener& listener : copy)
		{
			if (!listener.callback)continue;

			listener.callback(args...);
		}
	}

	/// <summary>
	/// 全イベントを削除
	/// </summary>
	void RemoveAll()
	{
		listeners_.clear();
	}

private:
	struct Listener
	{
		ListenerId id;
		Callback callback;
	};

	std::vector<Listener> listeners_;
	ListenerId nextListnerId_ = 1;
};