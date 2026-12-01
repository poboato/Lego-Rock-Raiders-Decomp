

#pragma once

#include "../common.h"

#include "Errors.h"
#include "Memory.h"

namespace ListSet
{
	// Converts to any pointer (and to a count) so calls through the stand-in type-check.
	struct vcm_any
	{
		template <class T> operator T*() const { return 0; }
		operator unsigned int() const { return 0; }
	};
	template <class TCont> class WrapperCollection
	{
	public:
		WrapperCollection(TCont& cont) : m_cont(&cont) {}
		void Initialise() {}
		void Shutdown() {}
		vcm_any Add(...) { return vcm_any(); }
		void AddList(...) {}
		void Remove(...) {}
		unsigned int CountAlive() const { return 0; }
		int IndexOf(...) const { return 0; }
		bool Contains(...) const { return false; }
	protected:
		TCont* m_cont;
	};
	template <class TItem, const size_t N> struct BasicContainer
	{
		typedef TItem value_type;
		TItem* listSet[N];
		TItem* freeList;
		unsigned int listCount;
	};
	template <class TItem, const size_t N> class Collection : public WrapperCollection<BasicContainer<TItem, N> >
	{
		typedef BasicContainer<TItem, N> container_type;
		container_type m_basicCont;
	public:
		Collection() : WrapperCollection<container_type>(m_basicCont) {}
		TItem* Add() { return 0; }
	};
	template <class TItem> inline bool IsAlive(const TItem* item) { return item != 0; }
	template <class TItem> inline void MemZero(TItem* item) { ::memset(item, 0, sizeof(TItem)); }
	// Not iteration: a plain copy vanilla functions use (AITask_Clone). Same body as ListSet.hpp.
	template <class TItem> inline void MemCopy(TItem* dest, const TItem* src)
	{
		TItem* tmpNextFree = dest->nextFree;
		::memcpy(dest, src, sizeof(TItem));
		dest->nextFree = tmpNextFree;
	}
}
