#pragma once

#include "../module.h"
#include "defines.h"




//
//Primary API

REFLEX_NS(DSP)

class Sample;

REFLEX_END




//
//Sample

class DSP::Sample final : 
	public Object,
	public StateMt
{
public:

	REFLEX_OBJECT(DSP::Sample, Object);

	static Sample & null;

	template <class TYPE> using ReferenceType = void;

	using MetaDataItem = Pair <Key32, Data::Archive::View>;



	//defines

	static constexpr UInt kPadding = 16;

	static const UInt32 kWavDataChunk = ID32("data");// 1635017060ul;

	static const File::ResourcePool::Ctr kResourcePoolCtr;


	typedef FunctionPointer <DSP::Sample*(const File::ResourcePool::StreamContext & ctx, Key32 id, System::FileHandle&)> Loader;

	REFLEX_DECLARE_KEY32(BitDepth);
	REFLEX_DECLARE_KEY32(LoopStart);
	REFLEX_DECLARE_KEY32(LoopLength);
	REFLEX_DECLARE_KEY32(Beats);



	//setup

	using Decoder = FunctionPointer <Sample*(Key32 id, File::Attributes::Status status, System::FileHandle & instream)>;
	static void RegisterFormat(WString::View ext, Loader loader, UInt32 magicbytes = 0);
	template <Decoder DECODE> static void RegisterDecoder(WString::View ext, UInt32 magicbytes = 0);

	static Array <WString::View> GetFormats();

	static bool IsRegisteredFormat(Key32 ext);



	//lifetime

	static ConstAlreadyRetained <Sample> Retrieve(File::ResourcePool::Lock & lock, WString::View path);		//from ResourcePool, retain it to keep it alive beyond the snapshot
	
	static Sample * Create(Key32 id, Float sr, UInt nchn, UInt length, ArrayView <MetaDataItem> metadata = {}, File::Attributes::Status status = File::Attributes::kStatusReady, Allocator & allocator = g_default_allocator);

	~Sample();


	
	//state
	
	void Wipe();


	ArrayView <Float*> Write();

	Float * WriteChannel(UInt channel);


	ArrayView <const Float*> Read() const;

	const Float * ReadChannel(UInt channel) const;


	Data::Archive::View GetMetadata(Key32 id, Data::Archive::View fallback = {}) const;



	//info
	
	const Key32 id;

	const Float samplerate;

	const UInt length;

	const UInt8 nchn;

	const File::Attributes::Status status;

	const ArrayView <MetaDataItem> metadata;



protected:

	friend class Reflex::Detail::Constructor <Sample>;
	
	Sample();

	Sample(Key32 id, Float sr, UInt nchn, UInt length, ArrayView <MetaDataItem> metadata, UIntNative metadata_offset, File::Attributes::Status status);


	bool m_debug_set;

	Float * m_channels[8];

	alignas(16) Float m_data[1];
};




//
//impl

template <DSP::Sample::Decoder DECODE> inline void DSP::Sample::RegisterDecoder(WString::View ext, UInt32 magicbytes)
{
	RegisterFormat(ext, [](const File::ResourcePool::StreamContext & ctx, Key32 id, System::FileHandle & instream)
	{
		return DECODE(id, ctx.status, instream);
	}, magicbytes);
}

REFLEX_INLINE ConstAlreadyRetained <DSP::Sample> DSP::Sample::Retrieve(File::ResourcePool::Lock & lock, WString::View path)
{
	REFLEX_ASSERT(module.IsInitialised());

	return lock.Retrieve<Sample>(path, Null<Data::PropertySet>(), kResourcePoolCtr);
}

REFLEX_INLINE ArrayView <Float*> DSP::Sample::Write()
{
	m_debug_set = true;

	Notify();

	return { m_channels, nchn };
}

REFLEX_INLINE Float * DSP::Sample::WriteChannel(UInt channel)
{
	m_debug_set = true;

	Notify();

	return m_channels[channel];
}

REFLEX_INLINE ArrayView <const Float*> DSP::Sample::Read() const
{
	return { m_channels, nchn };
}

REFLEX_INLINE const Float * DSP::Sample::ReadChannel(UInt channel) const
{
	return m_channels[channel];
}
