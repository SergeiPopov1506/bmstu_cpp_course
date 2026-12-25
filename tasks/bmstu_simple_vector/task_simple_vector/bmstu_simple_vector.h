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

	iterator begin() noexcept { return iterator(data_.get()); }

	iterator end() noexcept { return iterator(data_.get() + size_); }

	using const_iterator = iterator;

	const_iterator begin() const noexcept { return const_iterator(data_.get()); }

	const_iterator end() const noexcept { return const_iterator(data_.get() + size_); }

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
			throw std::out_of_range("Index out of range");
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

	void reserve(size_t new_cap) {
		if (new_cap <= capacity_) return;
		array_ptr<T> new_arr(new_cap);
		for (std::size_t i = 0; i < size_; i++){
			new_arr[i] = std::move(data_[i]);
		}
		data_ = std::move(new_arr);
		capacity_ = new_cap;
	}

	void resize(size_t new_size) { 
		if(new_size > capacity_){
			reserve(std::max(new_size, capacity_*2));
		}
		for (std::size_t i = size_; i < new_size; i++){
			data_[i] = T{};
		}
		size_ = new_size;
	}

	iterator insert(const_iterator where, T&& value) {
		size_t pos = static_cast<size_t>(where - begin());
		if (size_ == capacity_) reserve(capacity_ == 0 ? 1: capacity_ * 2);
		for (std::size_t i = size_; i > pos; i--){
			data_[i] = std::move(data_[i - 1]);
		}
		data_[pos] = std::move(value);
		size_++;
		return begin() + static_cast<iterator::difference_type>(pos);
	}

	iterator insert(const_iterator where, const T& value) {
		size_t pos = static_cast<size_t>(where - begin());
		if (size_ == capacity_) reserve(capacity_ * 2);
		for (std::size_t i = size_; i > pos; i--){
			data_[i] = std::move(data_[i-1]);
		}
		data_[pos] = value;
		size_++;
		return begin() + static_cast<iterator::difference_type>(pos);
	}

	void push_back(T&& value) {
		if (capacity_ == size_) reserve(capacity_ == 0 ? 1: capacity_ * 2);
		data_[size_++] = std::move(value);
	}

	void clear() noexcept {
		size_ = 0;
	}

	void push_back(const T& value) {
		if (capacity_ == size_) reserve(capacity_ == 0 ? 1 : capacity_ * 2);
		data_[size_++] = value;
	}

	bool empty() const noexcept { return size_ == 0; }

	void pop_back() {
		if (size_ > 0) size_--;
	}

	friend bool operator==(const simple_vector& lhs, const simple_vector& rhs)
	{
		if (lhs.size_ != rhs.size_) return false;
		for (size_t i = 0; i < lhs.size_; i++){
			if (!(lhs.data_[i] == rhs.data_[i])) return false;
		}
		return true;
	}

	friend bool operator!=(const simple_vector& lhs, const simple_vector& rhs)
	{
		return !(lhs == rhs);
	}

	friend auto operator<=>(const simple_vector& lhs, const simple_vector& rhs)
	{
		if (alphabet_compare(lhs, rhs)) return std::strong_ordering::less;
		if (alphabet_compare(rhs,lhs)) return std::strong_ordering::greater;
		return std::strong_ordering::equal;
	}

	friend std::ostream& operator<<(std::ostream& os, const simple_vector& vec)
	{
		return os;
	}
	iterator erase(iterator where) {
		size_t pos = static_cast<size_t>(where - begin());
		for (size_t i = pos; i < size_ - 1; i++){
			data_[i] = std::move(data_[i+1]);
		}
		size_--;
		return begin() + static_cast<iterator::difference_type>(pos);
	}

   private:
	static bool alphabet_compare(const simple_vector<T>& lhs, const simple_vector<T>& rhs)
	{
		const size_t min_size = std::min(lhs.size_, rhs.size_);
		for (size_t i = 0; i < min_size; i++){
			if (lhs.data_[i] < rhs.data_[i]) return true;
			if (lhs.data_[i] > rhs.data_[i]) return false;
		}
		return lhs.size_ < rhs.size_;
	}
	array_ptr<T> data_;
	size_t size_ = 0;
	size_t capacity_ = 0;
};
}  // namespace bmstu
