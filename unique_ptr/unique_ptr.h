#pragma once

#include <utility>
#include <functional>

namespace my_stl
{
	using nullptr_type = decltype(nullptr);

	template <typename T>
	class My_Unique_Ptr
	{
	private:
		T* owner = nullptr;
	public:
		explicit My_Unique_Ptr(T* src = nullptr)  noexcept : owner(src){}

		~My_Unique_Ptr() noexcept
		{
			delete owner;
		}

		// move
		My_Unique_Ptr(My_Unique_Ptr&& src) noexcept : owner(src.owner) // constructor
		{
			src.owner = nullptr;
		}
		My_Unique_Ptr& operator =(My_Unique_Ptr&& src) noexcept // assignemnt
		{
			if (this != &src)
			{
				T* tmp = owner;
				owner = src.owner;
				delete tmp;
				src.owner = nullptr;
			}
			return *this;
		}
		My_Unique_Ptr& operator =(nullptr_type) noexcept // assignemnt from null
		{
			T* tmp = owner;
			owner = nullptr;
			delete tmp;
			return *this;
		}

		// copy
		My_Unique_Ptr(const My_Unique_Ptr&) = delete;
		My_Unique_Ptr& operator =(const My_Unique_Ptr&) = delete;

		T& operator *() const noexcept { return *owner; }

		T* operator ->() const noexcept { return owner; }

		bool operator <(const My_Unique_Ptr& ptr) const noexcept { return std::less<T*>{}(owner, ptr.owner); }
		bool operator <=(const My_Unique_Ptr& ptr) const noexcept { return !std::less<T*>{}(ptr.owner, owner); }
		bool operator >(const My_Unique_Ptr& ptr) const noexcept { return std::less<T*>{}(ptr.owner, owner); }
		bool operator >=(const My_Unique_Ptr& ptr) const noexcept { return !std::less<T*>{}(owner, ptr.owner); }

		bool operator ==(const My_Unique_Ptr& ptr) const noexcept { return owner == ptr.owner; }
		bool operator ==(nullptr_type) const noexcept { return owner == nullptr; }
		bool operator !=(const My_Unique_Ptr& ptr) const noexcept { return owner != ptr.owner; }
		bool operator !=(nullptr_type) const noexcept { return owner != nullptr; }

		explicit operator bool() const noexcept { return owner != nullptr; }
	
		T* get() const noexcept { return owner; }

		T* release() noexcept
		{
			T* tmp = owner;
			owner = nullptr;
			return tmp;
		}

		void reset(T* src = nullptr) noexcept
		{
			T* tmp = owner;
			owner = src;
			delete tmp;
		}

		void swap(My_Unique_Ptr& ptr) noexcept
		{
			T* tmp = owner;
			owner = ptr.owner;
			ptr.owner = tmp;
		}
	};

	template <typename T, typename... Ts>
	My_Unique_Ptr<T> make_unique(Ts&&... params)
	{
		return My_Unique_Ptr<T>(new T(std::forward<Ts>(params)...));
	}
}
