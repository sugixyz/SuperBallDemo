#pragma once

#include"EventChannel.h"
#include<tuple>
#include<utility>

enum class EventId
{
	SCORE_CHANGED,
	TIMER_UPDATED,
	ADD_SCORE,
	SIZE
};

class EventBus
{
public:
	EventBus() = default;
	~EventBus() = default;

	//コピーの禁止
	EventBus(const EventBus&) = delete;
	EventBus& operator= (const EventBus&) = delete;

	/// <summary>
	/// 指定のイベントにリスナーを登録
	/// </summary>
	/// <typeparam name="Func">関数の引数</typeparam>
	/// <typeparam name="id">イベントID</typeparam>
	/// <param name="callback">登録するコールバック</param>
	/// <returns>リスナーのID</returns>
	template <EventId id,typename Func>
	ListenerId Subscribe(Func&& callback)
	{
		return GetChannel<id>().Add(std::forward<Func>(callback));
	}

	/// <summary>
	/// 指定のイベントからリスナーを解除
	/// </summary>
	/// <typeparam name="id">イベントID</typeparam>
	/// <param name="listenerId">削除したいリスナーID</param>
	template <EventId id>
	void Unsubscribe(ListenerId listenerId)
	{
		GetChannel<id>().Remove(listenerId);
	}

	/// <summary>
	/// 指定イベントの発火
	/// </summary>
	/// <typeparam name="...Args">引数の型</typeparam>
	/// <typeparam name="id">イベントID</typeparam>
	/// <param name="...args">引数</param>
	template <EventId id,typename... Args>
	void Publish(Args&&... args)
	{
		GetChannel<id>().Invoke(std::forward<Args>(args)...);
	}

	/// <summary>
	/// 指定イベントの全リスナー削除
	/// </summary>
	/// <typeparam name="id"></typeparam>
	template <EventId id>
	void Clear()
	{
		GetChannel<id>().RemoveAll();
	}

	/// <summary>
	/// 全イベントの全リスナー削除
	/// </summary>
	void ClearAll()
	{
		std::apply(
			[](auto&... channel){(channel.RemoveAll(), ...);}, 
			channels_
		);
	}

private:
	//イベントIDからチャンネルのインスタンスを取得
	template<EventId id>
	auto& GetChannel()
	{
		return std::get<static_cast<std::size_t>(id)>(channels_);
	}
private:
	using ChannelTuple = std::tuple<
		EventChannel<int>,
		EventChannel<float>,
		EventChannel<int>
	>;

	static_assert(
		std::tuple_size<ChannelTuple>::value == static_cast<std::size_t>(EventId::SIZE),
		"EventId and ChennelTuple size must match. "
	);

	ChannelTuple channels_;
};