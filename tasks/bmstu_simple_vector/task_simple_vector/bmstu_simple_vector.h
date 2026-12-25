#include <ostream>
#include <stdexcept>
#include <utility>
#include "array_ptr.h"

namespace bmstu
{
template <typename T>
class simple_vector
{
   public:
	class iterator
	{
	   public:
		using iterator_category = std::contiguous_iterator_tag;
		using value_type = T;
		using pointer = T*;
		using reference = T&;
		using difference_type = std::ptrdiff_t;

		iterator() =  default;

		iterator(const iterator& other) =  default;

		~iterator() = default;

		iterator(std::nullptr_t) noexcept : ptr_(nullptr) {} 

		iterator(iterator&& other) noexcept : ptr_(other.ptr_) {other.ptr_ = nullptr;}

		explicit iterator(pointer ptr) : ptr_(ptr) {} //

		reference operator*() const { return *ptr_; } //

		pointer operator->() const { return ptr_; } //

		friend pointer to_address(const iterator& it) noexcept //
		{
			return it.ptr_;
		}

		iterator& operator=(const iterator& other) = default; //

		iterator& operator=(iterator&& other) noexcept { 
			if (this != &other){
				ptr_ = other.ptr_;
				other.ptr_ = nullptr;
			}
			return *this;
	}

#pragma region Operators
		iterator& operator++() { 
			ptr_++;
			return *this;
		 }

		iterator& operator--() { 
			ptr_--;
			return *this; 
		}

		iterator operator++(int) { 
			iterator tmp(*this);
			++ptr_;
			return tmp; 
		}

		iterator operator--(int) {
			iterator tmp(*this);
			--ptr_;
			return *this;
		 }

		explicit operator bool() const { return ptr_ != nullptr; }

		friend bool operator==(const iterator& lhs, const iterator& rhs)
		{
			return lhs.ptr_ == rhs.ptr_;
		}

		friend bool operator==(const iterator& lhs, std::nullptr_t)
		{
			return lhs.ptr_ == nullptr;
		}

		iterator& operator=(std::nullptr_t) noexcept
		{
			ptr_ = nullptr;
			return *this;
		}

		friend bool operator==(std::nullptr_t, const iterator& rhs)
		{
			return rhs.ptr_ == nullptr;
		}

		friend bool operator!=(const iterator& lhs, const iterator& rhs)
		{
			return lhs.ptr_ != rhs.ptr_;
		}

		iterator operator+(const difference_type& n) const noexcept
		{
			return iterator(ptr_ + n);
		}

		iterator operator+=(const difference_type& n) noexcept
		{
			ptr_ += n;
			return *this;
		}

		iterator operator-(const difference_type& n) const noexcept
		{
			return iterator(ptr_ - n);
		}

		iterator operator-=(const difference_type& n) noexcept
		{
			ptr_ -= n;
			return *this;
		}

		friend difference_type operator-(const iterator& end,
										 const iterator& begin) noexcept
		{
			return end.ptr_ - begin.ptr_;
		}

#pragma endregion
	   private:
		pointer ptr_ = nullptr;
	};

	simple_vector() noexcept =  default;

	~simple_vector() =  default;

	simple_vector(std::initializer_list<T> init) noexcept : data_(init.size()), size_(init.size()), capacity_(init.size()){
		std::copy(init.begin(), init.end(), data_.get());
	}

	simple_vector(const simple_vector& other) : data_(other.size_), size_(other.size_), capacity_(other.size_){
		for (std::size_t i = 0; i < size_; i++){
			data_[i] = other.data_[i];
		}
	}

	simple_vector(simple_vector&& other) noexcept : data_(std::move(other.data_)), size_(other.size_), capacity_(other.capacity_) { 
		other.size_ = 0;
		other.capacity_ = 0;
	}

	simple_vector& operator=(const simple_vector& other) { 
		if (this != &other){
			simple_vector tmp(other);
			swap(tmp);
		}
		return *this;
	}

	simple_vector(size_t size, const T& value = T{}) : data_(size), size_(size), capacity_(size){
		for(std::size_t i = 0; i < size_; i++){
			data_[i] = value;
		}
	}

	iterator begin() noexcept { return nullptr; }

	iterator end() noexcept { return nullptr; }

	using const_iterator = iterator;

	const_iterator begin() const noexcept { return nullptr; }

	const_iterator end() const noexcept { return nullptr; }

	typename iterator::reference operator[](size_t index) noexcept
	{
		return data_[index];
	}

	typename const_iterator::reference operator[](size_t index) const noexcept
	{
		return data_[index];
	}

	typename iterator::reference at(size_t index) { 
		if (index >= size_){
			throw std::out_of_range("Out of range");
		} else return data_[index];
	 }

	typename const_iterator::reference at(size_t index) const
	{
		if (index >= size_){
			throw std::out_of_range("Out of range");
		} else return data_[index];
	}

	size_t size() const noexcept { return size_; }

	size_t capacity() const noexcept { return capacity_; }

	void swap(simple_vector& other) noexcept { 
		data_.swap(other.data_);
		std::swap(size_, other.size_);
		std::swap(capacity_, other.capacity_);
		}

	friend void swap(simple_vector& lhs, simple_vector& rhs) noexcept {lhs.swap(rhs);}

	void reserve(size_t new_cap) {}

	void resize(size_t new_size) { return; }

	iterator insert(const_iterator where, T&& value) { return nullptr; }

	iterator insert(const_iterator where, const T& value) { return nullptr; }

	void push_back(T&& value) {}

	void clear() noexcept {
		size_ = 0;
	}

	void push_back(const T& value) {}

	bool empty() const noexcept { return size_ == 0; }

	void pop_back() { return; }

	friend bool operator==(const simple_vector& lhs, const simple_vector& rhs)
	{
		return true;
	}

	friend bool operator!=(const simple_vector& lhs, const simple_vector& rhs)
	{
		return false;
	}

	friend auto operator<=>(const simple_vector& lhs, const simple_vector& rhs)
	{
		return true;
	}

	friend std::ostream& operator<<(std::ostream& os, const simple_vector& vec)
	{
		return os;
	}
	iterator erase(iterator where) { return nullptr; }

   private:
	static bool alphabet_compare(const simple_vector<T>& lhs,
								 const simple_vector<T>& rhs)
	{
		return false;
	}
	array_ptr<T> data_;
	size_t size_ = 0;
	size_t capacity_ = 0;
};
}  // namespace bmstu
