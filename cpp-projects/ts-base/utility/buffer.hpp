
/*******************************************************************************
** Toolset-ts-base                                                            **
** MIT License                                                                **
** Copyright (c) [2018] [Florian Lance]                                       **
**                                                                            **
** Permission is hereby granted, free of charge, to any person obtaining a    **
** copy of this software and associated documentation files (the "Software"), **
** to deal in the Software without restriction, including without limitation  **
** the rights to use, copy, modify, merge, publish, distribute, sublicense,   **
** and/or sell copies of the Software, and to permit persons to whom the      **
** Software is furnished to do so, subject to the following conditions:       **
**                                                                            **
** The above copyright notice and this permission notice shall be included in **
** all copies or substantial portions of the Software.                        **
**                                                                            **
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR **
** IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,   **
** FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL    **
** THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER **
** LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING    **
** FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER        **
** DEALINGS IN THE SOFTWARE.                                                  **
**                                                                            **
********************************************************************************/

#pragma once

// std
#include <vector>
#include <algorithm>
#include <span>
#include <cmath>

namespace tool {

using BinarySpan        = std::span<std::byte>;
using ConstBinarySpan   = std::span<const std::byte>;

template <typename ElementType>
struct Buffer{

    using Elem = ElementType;

    Buffer() = default;
    Buffer(const Buffer& other) = default;
    Buffer& operator=(const Buffer& other) = default;
    Buffer(Buffer&& other) = default;
    Buffer& operator=(Buffer&& other) = default;

    constexpr Buffer(std::initializer_list<ElementType> elements) : values(elements){}

    // memory
    [[nodiscard]] constexpr auto empty()                const noexcept  -> bool                 {return values.empty();}
    [[nodiscard]] constexpr auto size()                 const noexcept  -> size_t               {return values.size();}
    [[nodiscard]] constexpr auto element_bytes_size()   const noexcept  -> size_t               {return sizeof(Elem);}
    [[nodiscard]] constexpr auto bytes_size()           const noexcept  -> size_t               {return size()*element_bytes_size();}
    [[nodiscard]] constexpr auto capacity()             const noexcept  -> size_t               {return values.capacity();}
    constexpr auto resize(size_t size)                                  -> void                 {values.resize(size);}
    constexpr auto reserve(size_t capacity)                             -> void                 {values.reserve(capacity);}
    constexpr auto clear() noexcept                                     -> void                 {values.clear();}
    constexpr auto shrink_to_fit()                                      -> void                 {values.shrink_to_fit();}

    // get
    [[nodiscard]] constexpr auto get_data()                   noexcept  -> Elem*                {return values.data();}
    [[nodiscard]] constexpr auto get_data()             const noexcept  -> const Elem*          {return values.data();}
    [[nodiscard]] constexpr auto get_byte_data()              noexcept  -> std::byte*           {return reinterpret_cast<std::byte*>(get_data());}
    [[nodiscard]] constexpr auto get_byte_data()        const noexcept  -> const std::byte*     {return reinterpret_cast<const std::byte*>(get_data());}
    [[nodiscard]] constexpr auto operator[](size_t id)        noexcept  -> Elem&                {return values[id];}
    [[nodiscard]] constexpr auto operator[](size_t id)  const noexcept  -> const Elem&          {return values[id];}
    [[nodiscard]] constexpr auto at(size_t id)                          -> Elem&                {return values.at(id);}
    [[nodiscard]] constexpr auto at(size_t id)          const           -> const Elem&          {return values.at(id);}
    [[nodiscard]] constexpr auto back()                       noexcept  -> Elem&                {return values.back();}
    [[nodiscard]] constexpr auto back()                 const noexcept  -> const Elem&          {return values.back();}
    [[nodiscard]] constexpr auto front()                      noexcept  -> Elem&                {return values.front();}
    [[nodiscard]] constexpr auto front()                const noexcept  -> const Elem&          {return values.front();}

    // iterators
    [[nodiscard]] constexpr auto begin()                        noexcept                        {return values.begin();}
    [[nodiscard]] constexpr auto begin()                const   noexcept                        {return values.cbegin();}
    [[nodiscard]] constexpr auto cbegin()               const   noexcept                        {return values.cbegin();}
    [[nodiscard]] constexpr auto end()                          noexcept                        {return values.end();}
    [[nodiscard]] constexpr auto end()                  const   noexcept                        {return values.cend();}
    [[nodiscard]] constexpr auto cend()                 const   noexcept                        {return values.cend();}
    [[nodiscard]] constexpr auto rbegin()                       noexcept                        {return values.rbegin();}
    [[nodiscard]] constexpr auto rbegin()               const   noexcept                        {return values.rcbegin();}
    [[nodiscard]] constexpr auto rcbegin()              const   noexcept                        {return values.rcbegin();}
    [[nodiscard]] constexpr auto rend()                         noexcept                        {return values.rend();}
    [[nodiscard]] constexpr auto rend()                 const   noexcept                        {return values.rcend();}
    [[nodiscard]] constexpr auto rcend()                const   noexcept                        {return values.rcend();}   

    // spans
    [[nodiscard]] auto byte_span()                              noexcept -> BinarySpan          {return BinarySpan{get_byte_data(),static_cast<size_t>(size()*sizeof(Elem))};}
    [[nodiscard]] auto byte_span()                      const   noexcept -> ConstBinarySpan     {return ConstBinarySpan{get_byte_data(),static_cast<size_t>(size()*sizeof(Elem))};}
    [[nodiscard]] auto span()                                   noexcept -> std::span<Elem>     {return std::span<Elem>{get_data(), size()};}
    [[nodiscard]] auto span()                           const   noexcept -> std::span<const Elem>{return std::span<const Elem>{get_data(), size()};}
    template <typename TargetType>
    [[nodiscard]] auto cspan()                                  noexcept -> std::span<TargetType>{
        // static_assert(sizeof(Elem)%sizeof(TargetType) == 0, "Invalid size");
        return std::span<TargetType>{reinterpret_cast<TargetType*>(get_data()),static_cast<size_t>(size()*sizeof(Elem)/sizeof(TargetType))};
    }
    template <typename TargetType>
    [[nodiscard]] auto cspan()                          const   noexcept -> std::span<const TargetType>{
        // static_assert(sizeof(Elem)%sizeof(TargetType) == 0, "Invalid size");
        return std::span<const TargetType>{reinterpret_cast<const TargetType*>(get_data()), size()*sizeof(TargetType)};
    }
    [[nodiscard]] auto sub_span(size_t start, size_t subSize) noexcept -> std::span<Elem> {
        if(start < size()){
            if(start + subSize < size()){
                return std::span<Elem>{get_data() + start, subSize};
            }
            return std::span<Elem>{get_data() + start, size()-start};
        }
        return {};
    }

    [[nodiscard]] auto split_spans(size_t splitSize) noexcept -> Buffer<std::span<Elem>> {

        if(empty() || splitSize == 0){
            return {};
        }

        if(splitSize > size()){
            splitSize = size();
        }
        size_t count       = size() / splitSize;
        size_t rest        = size() % splitSize;
        size_t nbSplits    = count + ((rest != 0) ? 1 : 0);
        Buffer<std::span<Elem>> splits;
        splits.reserve(nbSplits);
        for(size_t id = 0; id < nbSplits; ++id){
            splits.push_back(sub_span(id * splitSize, splitSize));
        }
        return splits;
    }

    [[nodiscard]] auto split_bins_spans(std::span<size_t> bins) noexcept -> Buffer<std::span<Elem>> {

        if(empty() || bins.empty()){
            // invalid
            return {};
        }

        for(size_t id = 1; id < bins.size(); ++id){
            if(bins[id-1] > bins[id]){
                // invalid
                return;
            }
        }

        size_t nbBins = 0;
        for(const auto &bin : bins){
            ++nbBins;
            if(bin > size()){
                break;
            }
        }

        Buffer<std::span<Elem>> splits;
        for(size_t id = 0; id < nbBins; ++id){
            if(id != 0){
                splits.push_back(sub_span(bins[id-1],bins[id]-bins[id-1]));
            }else{
                splits.push_back(sub_span(0,bins[id]));
            }
        }
        return splits;
    }


    // add
    template <typename... Args>
    constexpr auto push_back(Args&&... nValues) {
        values.push_back(std::forward<Args>(nValues)...);
    }

    template <typename... Args>
    constexpr auto emplace_back(Args&&... nValues) {
        values.emplace_back(std::forward<Args>(nValues)...);
    }

    template <typename Arg>
    constexpr auto push_front(Arg &&nValue) -> void{
        values.push_back(std::forward<Arg>(nValue));
        std::rotate(rbegin(), rbegin() + 1, rend());
    }

    template <typename Arg>
    constexpr auto insert_at(size_t id, Arg &&nValue) -> void{
        if(id <= values.size()){
            values.insert(begin() + id, std::forward<Arg>(nValue));
        }
    }



    constexpr auto merge(const Buffer &valuesToMerge) noexcept -> void{

        if(valuesToMerge.empty()){
            return;
        }

        auto currentSize = size();
        resize(currentSize + valuesToMerge.size());
        std::copy(valuesToMerge.cbegin(), valuesToMerge.cend(), begin() + currentSize);
    }

    constexpr auto merge(Buffer &valuesToMerge) noexcept -> void{

        if(valuesToMerge.empty()){
            return;
        }

        auto currentSize = size();
        resize(currentSize + valuesToMerge.size());
        std::move(valuesToMerge.begin(), valuesToMerge.end(), begin() + currentSize);
    }

    constexpr auto fill(const Elem &value) -> void{
        if(size() > 0){
            std::fill(begin(), end(), value);
        }
    }

    // subset
    [[nodiscard]] constexpr auto copy_subset(size_t idStart, size_t idEnd) const -> Buffer {
        Buffer subBuffer;
        copy_subset_to(idStart, idEnd, subBuffer);
        return subBuffer;
    }

    constexpr auto copy_subset_to(size_t idStart, size_t idEnd, Buffer &subBuffer, size_t subBufferStart = 0) const -> size_t {

        if(idStart > idEnd){
            return 0;
        }
        if(idEnd > values.size()){
            idEnd = values.size();
        }

        auto subSetSize = idEnd-idStart;
        if(subBuffer.size() < subSetSize + subBufferStart){
            subBuffer.resize(subSetSize + subBufferStart );
        }

        std::copy(cbegin() + idStart, cbegin() + idEnd, subBuffer.begin() + subBufferStart);
        return subSetSize;
    }

    [[nodiscard]] constexpr auto copy_last_values(size_t count) const -> Buffer {
        Buffer subBuffer;
        copy_last_values_to(count, subBuffer, 0);
        return subBuffer;
    }

    constexpr auto copy_last_values_to(size_t count, Buffer &subBuffer, size_t subBufferStart = 0) const -> size_t {

        if(count > size()){
            count = size();
        }
        auto start = size() - count;

        return copy_subset_to(start, size(), subBuffer, subBufferStart);
    }

    constexpr auto copy(Buffer &copiedBuffer) const -> size_t {
        return copy_subset_to(0, size(), copiedBuffer, 0);
    }

    // remove
    constexpr auto remove_first() noexcept -> void{
        if(size() > 0){
            remove_at(0);
        }
    }
    constexpr auto remove_last() noexcept -> void{
        if(size() > 0){
            remove_at(size()-1);
        }
    }

    constexpr auto remove_from_to(size_t idStart, size_t idEnd) -> void{
        if(idStart >= idEnd){
            return;
        }
        if(idEnd > values.size()){
            idEnd = values.size();
        }
        values.erase(begin() + idStart, begin() + idEnd);
    }        

    constexpr auto remove_before(size_t id) -> void{
        if(id <= size()){
            values.erase(begin(), begin() + id);
        }
    }
    constexpr auto remove_after(size_t id) -> void{
        if(id < size()){
            resize(id+1);
        }
    }
    constexpr auto remove_at(size_t id) noexcept -> void{
        if(id < size()){
            values.erase(begin() + id, begin() + id + 1);
        }
    }

    constexpr auto keep_only(size_t id) -> void{
        if(id < size()){
            if(id != 0){
                std::swap(values[0], values[id]);
            }
            resize(1);
        }
    }

    constexpr auto keep_from_ids(const std::vector<size_t> &ids)  -> void{
        size_t cId = 0;
        for(const auto &id : ids){
            if(id != cId && id < size()){
                values[cId++] = std::move(values[id]);
            }
        }
        values.resize(cId);
    }

    constexpr auto remove_first_values_if_too_large(size_t maxSize, size_t newSize) -> void{
        if(size() > maxSize && newSize < maxSize){
            remove_from_to(0, size() - newSize);
        }
    }

    // constexpr auto mirror_values_both_sides(size_t periodSize, size_t nbPeriodsMirroring) -> void{

    //     size_t currentSize     = size();
    //     size_t currentDuration = currentSize / periodSize;

    //     if(currentDuration >= nbPeriodsMirroring){
    //         size_t paddingSize = nbPeriodsMirroring * periodSize;
    //         values.reserve(currentSize + paddingSize * 2);
    //         values.insert(end(),    rbegin(),   rbegin() + paddingSize);
    //         values.insert(begin(),  begin(),    begin()  + paddingSize);
    //         std::reverse(begin(), begin() + paddingSize);
    //     }else{

    //         int multiplier = std::ceil(1.0 * nbPeriodsMirroring / currentDuration);
    //         values.reserve(currentSize + currentSize * multiplier*2);
    //         for(int id = 0; id < multiplier; ++id){
    //             values.insert(end(),    rbegin(), rbegin() + currentSize);
    //             values.insert(begin(),  rbegin(), rbegin() + currentSize);
    //         }
    //     }
    // }

    constexpr auto mirror_values_both_sides(size_t paddingSize) -> void{

        size_t currentSize     = size();
        size_t targetSize      = currentSize + paddingSize * 2;

        if(currentSize >= paddingSize + 1){
            resize(targetSize);
            std::copy(begin(), begin() + currentSize, begin() + paddingSize);
            std::copy(rbegin() + paddingSize + 1, rbegin() + 2 * paddingSize + 1, begin() + currentSize + paddingSize);
            std::reverse_copy(begin() + paddingSize +1, begin() + 2*paddingSize +1, begin());

        }else{

            mirror_values_both_sides(size() - 1);

            while(size() != targetSize){
                int diff = targetSize - size();
                mirror_values_both_sides(diff/2);
            }
        }
    }

    constexpr auto remove_mirror_values_both_sides(size_t originalSize) -> void{
        size_t sizePadding = size() - originalSize;
        size_t oneSidePadding = sizePadding / 2;
        remove_before(oneSidePadding);
        resize(originalSize);
        // values.erase(begin(), oneSidePadding);

    }

    // [[nodiscard]] constexpr auto sum() const noexcept -> Elem{
    //     return std::accumulate(values.begin(), values.end(), Elem{});
    // }

    std::vector<Elem> values;
};



using BinaryBuffer = Buffer<std::byte>;

template <typename ElementType>
using Buffer2D  = Buffer<Buffer<ElementType>>;

template <typename ElementType>
using Buffer3D  = Buffer<Buffer2D<ElementType>>;

}
