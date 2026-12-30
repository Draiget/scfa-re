// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include "legacy/containers/SlabAllocator.h"

// rb_tree has two empty bases (comparator and allocator). The MSVC ABI gives every empty base after the
// first its own storage unless the class is marked empty_bases, which would add 4 bytes to every set and
// map on 32-bit Windows; the Itanium ABI (Linux, macOS) lays both out at offset 0 without it.
#if defined(__has_declspec_attribute)
#if __has_declspec_attribute(empty_bases)
#define FA_RB_TREE_EMPTY_BASES __declspec(empty_bases)
#endif
#endif
#ifndef FA_RB_TREE_EMPTY_BASES
#define FA_RB_TREE_EMPTY_BASES
#endif

/**
 * \file RbTree.h
 * \brief The owning red-black tree behind `fa::set`, `fa::multiset`, `fa::map` and `fa::multimap`.
 *
 * A tree is a header sentinel node plus an element count. The header's `parent` is the root, its `left` the
 * smallest node and its `right` the largest; every missing child points at the header, and `end()` is the
 * header. An iterator is one node pointer.
 */
#pragma pack(push, 4)

namespace fa
{
  namespace detail
  {
    /** Node colours. */
    inline constexpr std::uint8_t kRbRed = 0;
    inline constexpr std::uint8_t kRbBlack = 1;

    /** One tree node: the three links, the value, then the colour and the header mark. */
    template <class V>
    struct rb_node
    {
      rb_node* left;
      rb_node* parent;
      rb_node* right;
      V value;
      std::uint8_t color;
      std::uint8_t isNil;
    };

    /** True for the header sentinel, which every missing child link points at. */
    template <class V>
    [[nodiscard]] constexpr bool rb_is_nil(
      const rb_node<V>* const n
    ) noexcept
    {
      return n->isNil != 0;
    }

    /** Leftmost (smallest) node of the subtree rooted at `n`. */
    template <class V>
    [[nodiscard]] rb_node<V>* rb_min(
      rb_node<V>* n
    ) noexcept
    {
      while (!rb_is_nil(n->left)) {
        n = n->left;
      }
      return n;
    }

    /** Rightmost (largest) node of the subtree rooted at `n`. */
    template <class V>
    [[nodiscard]] rb_node<V>* rb_max(
      rb_node<V>* n
    ) noexcept
    {
      while (!rb_is_nil(n->right)) {
        n = n->right;
      }
      return n;
    }

    /** In-order successor of `n`; the header stays the header, so `++end()` does nothing. */
    template <class V>
    rb_node<V>* rb_increment(
      rb_node<V>* n
    ) noexcept
    {
      if (rb_is_nil(n)) {
        return n; // ++end() stays at end()
      }

      if (!rb_is_nil(n->right)) {
        return rb_min(n->right);
      }

      rb_node<V>* ancestor = n->parent;
      while (!rb_is_nil(ancestor) && n == ancestor->right) {
        n = ancestor;
        ancestor = ancestor->parent;
      }
      return ancestor;
    }

    /** In-order predecessor of `n`: the largest node from the header, and the header from the smallest node. */
    template <class V>
    rb_node<V>* rb_decrement(
      rb_node<V>* n
    ) noexcept
    {
      if (rb_is_nil(n)) {
        return n->right; // --end() -> rightmost
      }

      if (!rb_is_nil(n->left)) {
        return rb_max(n->left);
      }

      rb_node<V>* ancestor = n->parent;
      while (!rb_is_nil(ancestor) && n == ancestor->left) {
        n = ancestor;
        ancestor = ancestor->parent;
      }
      return rb_is_nil(n) ? n : ancestor;
    }

    /** Holds the key comparator; an empty comparator is a base class and takes no room. */
    template <class Compare, bool = std::is_empty_v<Compare> && !std::is_final_v<Compare>>
    class rb_compare_carrier;

    // Public inheritance: a private base would make comp() unusable when Compare is a private nested type of the
    // owning class (CD3DTextureBatcher::TextureAtlasEntryLess).
    template <class Compare>
    class rb_compare_carrier<Compare, true> : public Compare
    {
    public:
      rb_compare_carrier() = default;
      explicit rb_compare_carrier(
        const Compare& c
      )
        : Compare(c)
      {}

      [[nodiscard]] const Compare& comp() const noexcept
      {
        return *this;
      }
      [[nodiscard]] Compare& comp() noexcept
      {
        return *this;
      }
    };

    template <class Compare>
    class rb_compare_carrier<Compare, false>
    {
    public:
      rb_compare_carrier() = default;
      explicit rb_compare_carrier(
        const Compare& c
      )
        : comp_(c)
      {}

      [[nodiscard]] const Compare& comp() const noexcept
      {
        return comp_;
      }
      [[nodiscard]] Compare& comp() noexcept
      {
        return comp_;
      }

    private:
      Compare comp_{};
    };

    /** Holds the node allocator the same way. */
    template <class Alloc, bool = std::is_empty_v<Alloc> && !std::is_final_v<Alloc>>
    class rb_alloc_carrier;

    template <class Alloc>
    class rb_alloc_carrier<Alloc, true> : public Alloc
    {
    public:
      rb_alloc_carrier() = default;
      explicit rb_alloc_carrier(
        const Alloc& a
      )
        : Alloc(a)
      {}

      [[nodiscard]] const Alloc& alloc() const noexcept
      {
        return *this;
      }
      [[nodiscard]] Alloc& alloc() noexcept
      {
        return *this;
      }

      void swap_alloc(
        rb_alloc_carrier& other
      ) noexcept
      {
        std::swap(static_cast<Alloc&>(*this), static_cast<Alloc&>(other));
      }
    };

    template <class Alloc>
    class rb_alloc_carrier<Alloc, false>
    {
    public:
      rb_alloc_carrier() = default;
      explicit rb_alloc_carrier(
        const Alloc& a
      )
        : alloc_(a)
      {}

      [[nodiscard]] const Alloc& alloc() const noexcept
      {
        return alloc_;
      }
      [[nodiscard]] Alloc& alloc() noexcept
      {
        return alloc_;
      }

      void swap_alloc(
        rb_alloc_carrier& other
      ) noexcept
      {
        std::swap(alloc_, other.alloc_);
      }

    private:
      Alloc alloc_{};
    };

    /** Bidirectional iterator over a tree: one node pointer. */
    template <class Traits, bool IsConst>
    class rb_iterator
    {
    public:
      using iterator_category = std::bidirectional_iterator_tag;
      using value_type = typename Traits::value_type;
      using difference_type = std::ptrdiff_t;
      using node_type = rb_node<value_type>;
      using reference = std::conditional_t<IsConst, const value_type&, value_type&>;
      using pointer = std::conditional_t<IsConst, const value_type*, value_type*>;

      rb_iterator() noexcept = default;
      explicit rb_iterator(
        node_type* const n
      ) noexcept
        : node_(n)
      {}

      /** Implicit non-const to const conversion, as in the standard containers. */
      template <bool OtherConst>
        requires(IsConst && !OtherConst)
      rb_iterator(
        const rb_iterator<Traits, OtherConst>& other
      ) noexcept
        : node_(other.node())
      {}

      [[nodiscard]] reference operator*() const noexcept
      {
        assert(node_ != nullptr && !rb_is_nil(node_) && "fa tree iterator: dereferencing end()");
        return node_->value;
      }
      [[nodiscard]] pointer operator->() const noexcept
      {
        return std::addressof(**this);
      }

      rb_iterator& operator++() noexcept
      {
        node_ = rb_increment(node_);
        return *this;
      }
      rb_iterator operator++(
        int
      ) noexcept
      {
        const rb_iterator copy = *this;
        ++*this;
        return copy;
      }

      rb_iterator& operator--() noexcept
      {
        node_ = rb_decrement(node_);
        return *this;
      }
      rb_iterator operator--(
        int
      ) noexcept
      {
        const rb_iterator copy = *this;
        --*this;
        return copy;
      }

      [[nodiscard]] node_type* node() const noexcept
      {
        return node_;
      }

      template <bool OtherConst>
      [[nodiscard]] bool operator==(
        const rb_iterator<Traits, OtherConst>& other
      ) const noexcept
      {
        return node_ == other.node();
      }
      template <bool OtherConst>
      [[nodiscard]] bool operator!=(
        const rb_iterator<Traits, OtherConst>& other
      ) const noexcept
      {
        return node_ != other.node();
      }

    private:
      node_type* node_ = nullptr;
    };

    /** `fa::set` traits: the key is the stored value. */
    template <class Key, class Less = std::less<Key>, class Alloc = default_rb_allocator<Key>>
    struct rb_set_traits
    {
      using key_type = Key;
      using value_type = Key;
      using key_compare = Less;
      using allocator_type = Alloc;

      [[nodiscard]] static const key_type& key_of(
        const value_type& v
      ) noexcept
      {
        return v;
      }
    };

    /** `fa::map` traits: the key is `value_type::first`. */
    template <
      class Key,
      class T,
      class Less = std::less<Key>,
      class Alloc = default_rb_allocator<std::pair<const Key, T>>>
    struct rb_map_traits
    {
      using key_type = Key;
      using mapped_type = T;
      using value_type = std::pair<const Key, T>;
      using key_compare = Less;
      using allocator_type = Alloc;

      [[nodiscard]] static const key_type& key_of(
        const value_type& v
      ) noexcept
      {
        return v.first;
      }
    };

    /**
     * The tree: a pointer to the header and the element count; the comparator and an empty allocator take no
     * room. 64-bit trees also carry a `local_slab_allocator` (SlabAllocator.h) as a base.
     */
    template <class Traits, class Allocator = typename Traits::allocator_type>
    class FA_RB_TREE_EMPTY_BASES rb_tree :
      private rb_compare_carrier<typename Traits::key_compare>,
      private rb_alloc_carrier<
        typename std::allocator_traits<Allocator>::template rebind_alloc<rb_node<typename Traits::value_type>>>
    {
      using carrier = rb_compare_carrier<typename Traits::key_compare>;

    public:
      using key_type = typename Traits::key_type;
      using value_type = typename Traits::value_type;
      using key_compare = typename Traits::key_compare;
      using allocator_type = Allocator;
      using size_type = std::uint32_t;
      using difference_type = std::ptrdiff_t;
      using node_type = rb_node<value_type>;
      using node_allocator_type = typename std::allocator_traits<allocator_type>::template rebind_alloc<node_type>;
      using alloc_carrier = rb_alloc_carrier<node_allocator_type>;
      using iterator = rb_iterator<Traits, false>;
      using const_iterator = rb_iterator<Traits, true>;

      // ---- lifetime ----------------------------------------------------

      /** An empty tree: buys the header, which points at itself three times. */
      rb_tree()
        : head_(buy_head())
        , size_(0)
      {}

      explicit rb_tree(
        const key_compare& comp
      )
        : carrier(comp)
        , head_(buy_head())
        , size_(0)
      {}

      explicit rb_tree(
        const allocator_type& a
      )
        : alloc_carrier(node_allocator_type(a))
        , head_(buy_head())
        , size_(0)
      {}

      rb_tree(
        const key_compare& comp,
        const allocator_type& a
      )
        : carrier(comp)
        , alloc_carrier(node_allocator_type(a))
        , head_(buy_head())
        , size_(0)
      {}

      /**
       * Copies by inserting the source's values in ascending order with the unique insert, so the copy's shape can
       * differ from the source's and a copied multiset or multimap loses its equal keys
       * (FaMultiset.DISABLED_CopyKeepsDuplicates).
       */
      rb_tree(
        const rb_tree& other
      )
        : carrier(static_cast<const carrier&>(other))
        , alloc_carrier(
            std::allocator_traits<node_allocator_type>::select_on_container_copy_construction(other.alloc())
          )
        , head_(buy_head())
        , size_(0)
      {
        try {
          copy_from(other);
        } catch (...) {
          erase_range(leftmost(), header());
          free_raw(head_);
          head_ = nullptr;
          size_ = 0;
          throw;
        }
      }

      rb_tree(
        const rb_tree& other,
        const allocator_type& a
      )
        : carrier(static_cast<const carrier&>(other))
        , alloc_carrier(node_allocator_type(a))
        , head_(buy_head())
        , size_(0)
      {
        try {
          copy_from(other);
        } catch (...) {
          erase_range(leftmost(), header());
          free_raw(head_);
          head_ = nullptr;
          size_ = 0;
          throw;
        }
      }

      rb_tree& operator=(
        const rb_tree& other
      )
      {
        if (this != &other) {
          clear();
          static_cast<carrier&>(*this) = static_cast<const carrier&>(other);
          if constexpr (std::allocator_traits<node_allocator_type>::propagate_on_container_copy_assignment::value) {
            if (this->alloc() != other.alloc()) {
              free_raw(head_);
              static_cast<alloc_carrier&>(*this) = static_cast<const alloc_carrier&>(other);
              head_ = buy_head();
            }
          }
          copy_from(other);
        }
        return *this;
      }

      rb_tree(
        rb_tree&& other
      ) noexcept
        : carrier(static_cast<carrier&&>(other))
        , alloc_carrier(static_cast<alloc_carrier&&>(other))
        , head_(nullptr)
        , size_(0)
      {
        adopt_from(other);
      }

      rb_tree(
        rb_tree&& other,
        const allocator_type& a
      )
        : carrier(static_cast<carrier&&>(other))
        , alloc_carrier(node_allocator_type(a))
        , head_(nullptr)
        , size_(0)
      {
        if (this->alloc() == other.alloc()) {
          adopt_from(other);
        } else {
          head_ = buy_head();
          copy_from(other);
          other.clear();
        }
      }

      rb_tree& operator=(
        rb_tree&& other
      ) noexcept
      {
        if (this != &other) {
          clear();
          free_raw(head_);
          static_cast<carrier&>(*this) = static_cast<carrier&&>(other);
          if constexpr (std::allocator_traits<node_allocator_type>::propagate_on_container_move_assignment::value) {
            static_cast<alloc_carrier&>(*this) = static_cast<alloc_carrier&&>(other);
          }
          adopt_from(other);
        }
        return *this;
      }

      /** Destroys every element, largest key first, then frees the header. */
      ~rb_tree()
      {
        erase_range(leftmost(), header());
        free_raw(head_);
        head_ = nullptr;
        size_ = 0;
      }

      // ---- observers ---------------------------------------------------

      [[nodiscard]] const key_compare& key_comp() const noexcept
      {
        return this->comp();
      }

      /** The header sentinel, which is `end()`. */
      [[nodiscard]] node_type* header() const noexcept
      {
        return head_;
      }
      [[nodiscard]] node_type* root() const noexcept
      {
        return head_->parent;
      }
      [[nodiscard]] node_type* leftmost() const noexcept
      {
        return head_->left;
      }
      [[nodiscard]] node_type* rightmost() const noexcept
      {
        return head_->right;
      }

      [[nodiscard]] size_type size() const noexcept
      {
        return size_;
      }
      [[nodiscard]] bool empty() const noexcept
      {
        return size_ == 0;
      }

      /** Most elements a tree may hold: the values that fit 32 bits of bytes. */
      [[nodiscard]] static constexpr size_type max_size() noexcept
      {
        constexpr std::uint32_t count = 0xFFFFFFFFu / sizeof(value_type);
        return count != 0u ? count : 1u;
      }

      // ---- lookup ------------------------------------------------------

      /** First node whose key does not order before `k`, or the header. */
      [[nodiscard]] node_type* lower_bound_node(
        const key_type& k
      ) const
      {
        node_type* found = head_;
        for (node_type* n = root(); !rb_is_nil(n);) {
          if (this->comp()(Traits::key_of(n->value), k)) {
            n = n->right;
          } else {
            found = n;
            n = n->left;
          }
        }
        return found;
      }

      /** First node whose key orders after `k`, or the header. */
      [[nodiscard]] node_type* upper_bound_node(
        const key_type& k
      ) const
      {
        node_type* found = head_;
        for (node_type* n = root(); !rb_is_nil(n);) {
          if (this->comp()(k, Traits::key_of(n->value))) {
            found = n;
            n = n->left;
          } else {
            n = n->right;
          }
        }
        return found;
      }

      [[nodiscard]] std::pair<node_type*, node_type*> equal_range(
        const key_type& k
      ) const
      {
        return {lower_bound_node(k), upper_bound_node(k)};
      }

      [[nodiscard]] size_type count(
        const key_type& k
      ) const
      {
        const std::pair<node_type*, node_type*> range = equal_range(k);
        size_type result = 0;
        for (node_type* n = range.first; n != range.second; n = rb_increment(n)) {
          ++result;
        }
        return result;
      }

      /** Node holding `k` (the first of equal keys), or the header when absent. */
      [[nodiscard]] node_type* find_node(
        const key_type& k
      ) const
      {
        node_type* const found = lower_bound_node(k);
        if (rb_is_nil(found) || this->comp()(k, Traits::key_of(found->value))) {
          return head_;
        }
        return found;
      }

      // ---- modifiers ---------------------------------------------------

      /** Inserts `v` behind every equal key, so equal keys stay in insertion order. */
      node_type* insert_equal(
        const value_type& v
      )
      {
        node_type* where = head_;
        bool addLeft = true;
        for (node_type* n = root(); !rb_is_nil(n);) {
          where = n;
          addLeft = this->comp()(Traits::key_of(v), Traits::key_of(n->value));
          n = addLeft ? n->left : n->right;
        }

        return insert_at(addLeft, where, v);
      }

      /** Inserts `v` unless its key is present; then answers with the node that holds the key and `false`. */
      std::pair<node_type*, bool> insert_unique(
        const value_type& v
      )
      {
        node_type* where = head_;
        bool addLeft = true;
        for (node_type* n = root(); !rb_is_nil(n);) {
          where = n;
          addLeft = this->comp()(Traits::key_of(v), Traits::key_of(n->value));
          n = addLeft ? n->left : n->right;
        }

        node_type* probe = where;
        if (addLeft) {
          if (where == leftmost()) {
            return {insert_at(true, where, v), true};
          }
          probe = rb_decrement(where);
        }

        if (this->comp()(Traits::key_of(probe->value), Traits::key_of(v))) {
          return {insert_at(addLeft, where, v), true};
        }
        return {probe, false};
      }

      /** Unique insert that tries the gap at `hint` first and falls back to `insert_unique` when `v` does not belong
       * there. */
      node_type* insert_hint(
        const_iterator hint,
        const value_type& v
      )
      {
        if (size_ == 0) {
          return insert_at(true, head_, v);
        }

        node_type* const at = hint.node();
        if (at == leftmost()) {
          if (this->comp()(Traits::key_of(v), Traits::key_of(at->value))) {
            return insert_at(true, at, v);
          }
        } else if (rb_is_nil(at)) {
          if (this->comp()(Traits::key_of(rightmost()->value), Traits::key_of(v))) {
            return insert_at(false, rightmost(), v);
          }
        } else if (this->comp()(Traits::key_of(v), Traits::key_of(at->value))) {
          node_type* const before = rb_decrement(at);
          if (this->comp()(Traits::key_of(before->value), Traits::key_of(v))) {
            return rb_is_nil(before->right) ? insert_at(false, before, v) : insert_at(true, at, v);
          }
        } else if (this->comp()(Traits::key_of(at->value), Traits::key_of(v))) {
          node_type* const after = rb_increment(at);
          if (rb_is_nil(after) || this->comp()(Traits::key_of(v), Traits::key_of(after->value))) {
            return rb_is_nil(at->right) ? insert_at(false, at, v) : insert_at(true, after, v);
          }
        }

        return insert_unique(v).first;
      }

      /** The hinted insert of the multi containers: an equal key may go on either side of the hint. */
      node_type* insert_hint_equal(
        const_iterator hint,
        const value_type& v
      )
      {
        if (size_ == 0) {
          return insert_at(true, head_, v);
        }

        node_type* const at = hint.node();
        if (at == leftmost()) {
          if (!this->comp()(Traits::key_of(at->value), Traits::key_of(v))) {
            return insert_at(true, at, v);
          }
        } else if (rb_is_nil(at)) {
          if (!this->comp()(Traits::key_of(v), Traits::key_of(rightmost()->value))) {
            return insert_at(false, rightmost(), v);
          }
        } else {
          if (!this->comp()(Traits::key_of(at->value), Traits::key_of(v))) {
            node_type* const before = rb_decrement(at);
            if (!this->comp()(Traits::key_of(v), Traits::key_of(before->value))) {
              return rb_is_nil(before->right) ? insert_at(false, before, v) : insert_at(true, at, v);
            }
          }

          if (!this->comp()(Traits::key_of(v), Traits::key_of(at->value))) {
            node_type* const after = rb_increment(at);
            if (rb_is_nil(after) || !this->comp()(Traits::key_of(after->value), Traits::key_of(v))) {
              return rb_is_nil(at->right) ? insert_at(false, at, v) : insert_at(true, after, v);
            }
          }
        }

        return insert_equal(v);
      }

      /**
       * Unique emplace. The value is built in a fresh node before the search, as its key is only reachable through the
       * value, and the node is freed again when the key is present.
       */
      template <class... Args>
      std::pair<node_type*, bool> emplace_unique(
        Args&&... args
      )
      {
        node_type* const fresh = buy_node(std::forward<Args>(args)...);
        const key_type& k = Traits::key_of(fresh->value);

        node_type* where = head_;
        bool addLeft = true;
        for (node_type* n = root(); !rb_is_nil(n);) {
          where = n;
          addLeft = this->comp()(k, Traits::key_of(n->value));
          n = addLeft ? n->left : n->right;
        }

        const bool linkAtFront = addLeft && where == leftmost();
        if (!linkAtFront) {
          node_type* const probe = addLeft ? rb_decrement(where) : where;
          if (!this->comp()(Traits::key_of(probe->value), k)) {
            free_node(fresh);
            return {probe, false};
          }
        }

        if (max_size() - 1u <= size_) {
          free_node(fresh);
          throw_too_long();
        }
        link_and_rebalance(addLeft, where, fresh);
        return {fresh, true};
      }

      /**
       * Unlinks and destroys `erased` and returns its successor; throws `std::out_of_range` for the header. Every
       * other node keeps its address: a node with two children is replaced by relinking its successor.
       */
      node_type* erase_node(
        node_type* const erased
      )
      {
        assert(erased != nullptr && "fa tree: erasing a null node");
        if (rb_is_nil(erased)) {
          throw std::out_of_range("bad iterator for map/set<T>");
        }

        node_type* const next = rb_increment(erased);

        node_type* lifted = erased;
        node_type* fix = nullptr;
        node_type* fixParent = nullptr;

        if (rb_is_nil(erased->left)) {
          fix = erased->right;
        } else if (rb_is_nil(erased->right)) {
          fix = erased->left;
        } else {
          lifted = next; // in-order successor of a two-child node
          fix = lifted->right;
        }

        if (lifted == erased) {
          // At most one subtree: relink it in place.
          fixParent = erased->parent;
          if (!rb_is_nil(fix)) {
            fix->parent = fixParent;
          }

          if (root() == erased) {
            head_->parent = fix;
          } else if (fixParent->left == erased) {
            fixParent->left = fix;
          } else {
            fixParent->right = fix;
          }

          if (leftmost() == erased) {
            head_->left = rb_is_nil(fix) ? fixParent : rb_min(fix);
          }
          if (rightmost() == erased) {
            head_->right = rb_is_nil(fix) ? fixParent : rb_max(fix);
          }
        } else {
          // Two subtrees: `lifted` (the successor) takes the erased slot.
          erased->left->parent = lifted;
          lifted->left = erased->left;

          if (lifted == erased->right) {
            fixParent = lifted;
          } else {
            fixParent = lifted->parent;
            if (!rb_is_nil(fix)) {
              fix->parent = fixParent;
            }
            fixParent->left = fix;
            lifted->right = erased->right;
            erased->right->parent = lifted;
          }

          if (root() == erased) {
            head_->parent = lifted;
          } else if (erased->parent->left == erased) {
            erased->parent->left = lifted;
          } else {
            erased->parent->right = lifted;
          }

          lifted->parent = erased->parent;
          std::swap(lifted->color, erased->color);
        }

        if (erased->color == kRbBlack) {
          erase_rebalance(fix, fixParent);
        }

        free_node(erased);
        if (size_ > 0) {
          --size_;
        }
        return next;
      }

      /** Erases `[first, last)` in ascending order and returns `last`; the whole tree goes through `clear()`. */
      node_type* erase_range(
        node_type* const first,
        node_type* const last
      )
      {
        if (first == leftmost() && last == header()) {
          clear();
          return leftmost();
        }

        iterator cursor(first);
        const iterator stop(last);
        while (cursor != stop) {
          // Step first, then erase the node the cursor left.
          (void)erase_node((cursor++).node());
        }
        return cursor.node();
      }

      /** Erases every element equal to `k` and returns how many there were. */
      size_type erase(
        const key_type& k
      )
      {
        const std::pair<node_type*, node_type*> range = equal_range(k);
        size_type count = 0;
        for (node_type* n = range.first; n != range.second; n = rb_increment(n)) {
          ++count;
        }
        (void)erase_range(range.first, range.second);
        return count;
      }

      /** Destroys every element, largest key first, and leaves the tree empty. */
      void clear() noexcept
      {
        destroy_subtree(root());
        head_->parent = head_;
        head_->left = head_;
        head_->right = head_;
        size_ = 0;
      }

      void swap(
        rb_tree& other
      ) noexcept
      {
        if (this == &other) {
          return;
        }
        std::swap(static_cast<carrier&>(*this), static_cast<carrier&>(other));
        if constexpr (std::allocator_traits<node_allocator_type>::propagate_on_container_swap::value) {
          this->swap_alloc(other);
        } else if (this->alloc() != other.alloc()) {
          this->swap_alloc(other);
        }
        std::swap(head_, other.head_);
        std::swap(size_, other.size_);
      }

    private:
      // ---- node storage ------------------------------------------------

      [[noreturn]] static void throw_too_long()
      {
        throw std::length_error("map/set<T> overlong");
      }

      /** Storage for one node. */
      [[nodiscard]] node_type* alloc_raw()
      {
        return std::allocator_traits<node_allocator_type>::allocate(this->alloc(), 1);
      }

      void free_raw(
        node_type* const n
      ) noexcept
      {
        std::allocator_traits<node_allocator_type>::deallocate(this->alloc(), n, 1);
      }

      /** Allocates the header: a whole node (the colour and the mark lie behind the value) whose value is never built.
       */
      [[nodiscard]] node_type* buy_head()
      {
        node_type* const h = alloc_raw();
        h->left = h;
        h->parent = h;
        h->right = h;
        h->color = kRbBlack;
        h->isNil = 1;
        return h;
      }

      /** Allocates a red node with both children at the header and builds its value; frees the node if that throws. */
      template <class... Args>
      [[nodiscard]] node_type* buy_node(
        Args&&... args
      )
      {
        node_type* const n = alloc_raw();
        n->left = head_;
        n->parent = head_;
        n->right = head_;
        n->color = kRbRed;
        n->isNil = 0;
        try {
          ::new (static_cast<void*>(std::addressof(n->value))) value_type(std::forward<Args>(args)...);
        } catch (...) {
          free_raw(n);
          throw;
        }
        return n;
      }

      void free_node(
        node_type* const n
      ) noexcept
      {
        n->value.~value_type();
        free_raw(n);
      }

      /** Destroys the subtree at `rootNode`, largest key first: a call for each right child, a loop to the left. */
      void destroy_subtree(
        node_type* rootNode
      ) noexcept
      {
        for (node_type* n = rootNode; !rb_is_nil(n); rootNode = n) {
          destroy_subtree(n->right);
          n = n->left;
          free_node(rootNode);
        }
      }

      /** Inserts every value of `other` in ascending order into this tree, which is empty. */
      void copy_from(
        const rb_tree& other
      )
      {
        for (node_type* n = other.leftmost(); !rb_is_nil(n); n = rb_increment(n)) {
          (void)insert_unique(n->value);
        }
      }

      void adopt_from(
        rb_tree& other
      ) noexcept
      {
        head_ = other.head_;
        size_ = other.size_;
        other.head_ = other.buy_head();
        other.size_ = 0;
      }

      // ---- structure ---------------------------------------------------

      /** Lifts `n`'s right child into `n`'s place. */
      void rotate_left(
        node_type* const n
      ) noexcept
      {
        node_type* const pivot = n->right;
        n->right = pivot->left;
        if (!rb_is_nil(pivot->left)) {
          pivot->left->parent = n;
        }
        pivot->parent = n->parent;

        if (n == root()) {
          head_->parent = pivot;
        } else if (n == n->parent->left) {
          n->parent->left = pivot;
        } else {
          n->parent->right = pivot;
        }

        pivot->left = n;
        n->parent = pivot;
      }

      /** Lifts `n`'s left child into `n`'s place. */
      void rotate_right(
        node_type* const n
      ) noexcept
      {
        node_type* const pivot = n->left;
        n->left = pivot->right;
        if (!rb_is_nil(pivot->right)) {
          pivot->right->parent = n;
        }
        pivot->parent = n->parent;

        if (n == root()) {
          head_->parent = pivot;
        } else if (n == n->parent->right) {
          n->parent->right = pivot;
        } else {
          n->parent->left = pivot;
        }

        pivot->right = n;
        n->parent = pivot;
      }

      /** Buys a node and links it under `where` on the given side; throws `std::length_error` at `max_size() - 1`
       * elements. */
      template <class... Args>
      node_type* insert_at(
        const bool addLeft,
        node_type* const where,
        Args&&... args
      )
      {
        if (max_size() - 1u <= size_) {
          throw_too_long();
        }
        node_type* const fresh = buy_node(std::forward<Args>(args)...);
        link_and_rebalance(addLeft, where, fresh);
        return fresh;
      }

      /** Links `fresh` under `where`, keeps the header's root, smallest and largest links, and restores the red-black
       * rules. */
      void link_and_rebalance(
        const bool addLeft,
        node_type* const where,
        node_type* const fresh
      ) noexcept
      {
        ++size_;

        if (where == head_) {
          head_->parent = fresh;
          head_->left = fresh;
          head_->right = fresh;
        } else if (addLeft) {
          where->left = fresh;
          if (where == leftmost()) {
            head_->left = fresh;
          }
        } else {
          where->right = fresh;
          if (where == rightmost()) {
            head_->right = fresh;
          }
        }
        fresh->parent = where;

        for (node_type* n = fresh; n->parent->color == kRbRed;) {
          node_type* const parent = n->parent;
          node_type* const grand = parent->parent;

          if (parent == grand->left) {
            node_type* const uncle = grand->right;
            if (uncle->color == kRbRed) {
              parent->color = kRbBlack;
              uncle->color = kRbBlack;
              grand->color = kRbRed;
              n = grand;
            } else {
              if (n == parent->right) {
                n = parent;
                rotate_left(n);
              }
              n->parent->color = kRbBlack;
              n->parent->parent->color = kRbRed;
              rotate_right(n->parent->parent);
            }
          } else {
            node_type* const uncle = grand->left;
            if (uncle->color == kRbRed) {
              parent->color = kRbBlack;
              uncle->color = kRbBlack;
              grand->color = kRbRed;
              n = grand;
            } else {
              if (n == parent->left) {
                n = parent;
                rotate_right(n);
              }
              n->parent->color = kRbBlack;
              n->parent->parent->color = kRbRed;
              rotate_left(n->parent->parent);
            }
          }
        }

        root()->color = kRbBlack;
      }

      /** Restores the black heights after a black node was unlinked. */
      void erase_rebalance(
        node_type* fix,
        node_type* fixParent
      ) noexcept
      {
        for (; fix != root() && fix->color == kRbBlack; fixParent = fix->parent) {
          if (fix == fixParent->left) {
            node_type* sibling = fixParent->right;
            if (sibling->color == kRbRed) {
              sibling->color = kRbBlack;
              fixParent->color = kRbRed;
              rotate_left(fixParent);
              sibling = fixParent->right;
            }

            if (rb_is_nil(sibling)) {
              fix = fixParent;
            } else if (sibling->left->color == kRbBlack && sibling->right->color == kRbBlack) {
              sibling->color = kRbRed;
              fix = fixParent;
            } else {
              if (sibling->right->color == kRbBlack) {
                sibling->left->color = kRbBlack;
                sibling->color = kRbRed;
                rotate_right(sibling);
                sibling = fixParent->right;
              }
              sibling->color = fixParent->color;
              fixParent->color = kRbBlack;
              sibling->right->color = kRbBlack;
              rotate_left(fixParent);
              return; // black heights match again; root is still black
            }
          } else {
            node_type* sibling = fixParent->left;
            if (sibling->color == kRbRed) {
              sibling->color = kRbBlack;
              fixParent->color = kRbRed;
              rotate_right(fixParent);
              sibling = fixParent->left;
            }

            if (rb_is_nil(sibling)) {
              fix = fixParent;
            } else if (sibling->right->color == kRbBlack && sibling->left->color == kRbBlack) {
              sibling->color = kRbRed;
              fix = fixParent;
            } else {
              if (sibling->left->color == kRbBlack) {
                sibling->right->color = kRbBlack;
                sibling->color = kRbRed;
                rotate_left(sibling);
                sibling = fixParent->left;
              }
              sibling->color = fixParent->color;
              fixParent->color = kRbBlack;
              sibling->left->color = kRbBlack;
              rotate_right(fixParent);
              return;
            }
          }
        }

        fix->color = kRbBlack;
      }

      // ---- Members ----
      node_type* head_;
      size_type size_;
    };

  } // namespace detail
} // namespace fa

#pragma pack(pop)
