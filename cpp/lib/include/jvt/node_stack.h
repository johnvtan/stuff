#pragma once

#include "jvt/defer.h"
#include "jvt/internal/macros.h"

#include <memory>

namespace jvt {

// Node-based stack that has pointer stability.
template <typename T, typename Allocator = std::allocator<T>> class NodeStack {
  struct Node {
    // Construct a Node from arguments for T, next is always nullptr by default
    template <typename... Args>
    Node(Args &&...args) : value(std::forward<Args>(args)...) {}

    Node *next = nullptr;
    T value;
  };

  // Node allocator uses rebind_alloc to use the Allocator to allocate nodes
  // rather than just T.
  using NodeAllocator =
      typename std::allocator_traits<Allocator>::template rebind_alloc<Node>;
  using NodeAllocatorTraits = std::allocator_traits<NodeAllocator>;

public:
  NodeStack(Allocator alloc = {}) : alloc_(alloc) {}
  // copy construct
  NodeStack(const NodeStack &other) : alloc_(other.alloc_) {
    // append to tail to get the correct order.
    Node *tail = nullptr;
    auto destroy_guard = jvt::defer([&]() { DestroyAllNodes(); });

    for (Node *curr = other.head_; curr; curr = curr->next) {
      Node *copy = CreateNode(curr->value);
      if (!tail) {
        tail = head_ = copy;
      } else {
        tail->next = copy;
        tail = copy;
      }
    }

    destroy_guard.Cancel();
  }

  // move construct
  NodeStack(NodeStack &&other) : alloc_(other.alloc_) {
    head_ = other.head_;
    other.head_ = nullptr;
  }

  NodeStack &operator=(const NodeStack &other) {
    // basically copy and swap
    if (this != &other) {
      NodeStack copy{other};
      *this = std::move(copy);
    }
    return *this;
  }

  NodeStack &operator=(NodeStack &&other) {
    if (this != &other) {
      // this should be noexcept
      DestroyAllNodes();

      alloc_ = other.alloc_;
      head_ = other.head_;
      other.head_ = nullptr;
    }
    return *this;
  }

  ~NodeStack() noexcept { DestroyAllNodes(); }

  void push(const T &value) { emplace(value); }

  void push(T &&value) { emplace(std::move(value)); }

  template <typename... Args> void emplace(Args &&...args) {
    Node *node = CreateNode(std::forward<Args>(args)...);

    // add the node to the linked list
    node->next = head_;
    head_ = node;
  }

  // May throw if empty
  void pop() {
    CHECK(!empty(), "cannot pop from empty stack");
    UnsafeDestroyTop();
  }

  // throws if empty
  T &top() {
    CHECK(!empty(), "cannot get top of empty stack");
    return head_->value;
  }

  // throws if empty
  const T &top() const {
    CHECK(!empty(), "cannot get top of empty stack");
    return head_->value;
  }

  bool empty() const { return head_ == nullptr; }
  size_t size_slow() const {
    size_t count = 0;
    Node *curr = head_;
    while (curr != nullptr) {
      ++count;
      curr = curr->next;
    }
    return count;
  }

private:
  // requires !empty()
  void UnsafeDestroyTop() {
    // remove head_ from the list first so that there's no chance
    // that NodeStack points to some destructed element, if for some reason
    // anything later in this function throws.
    Node *old_head = head_;
    head_ = head_->next;

    NodeAllocator node_alloc{alloc_};

    // assumes that ~T does not throw
    NodeAllocatorTraits::destroy(node_alloc, old_head);

    // idk what to do if this throws
    NodeAllocatorTraits::deallocate(node_alloc, old_head, 1);
  }
  template <typename... Args> Node *CreateNode(Args &&...args) {
    NodeAllocator node_alloc{alloc_};

    // first, allocate new storage for a new node.
    // might throw, but okay because we haven't modified this.
    // If allocate throws, I'm going to rely on allocate cleaning up
    // after itself.
    Node *node = NodeAllocatorTraits::allocate(node_alloc, 1);

    // then construct the node. might throw, in which case we need to deallocate
    // node.
    auto deallocate_guard = jvt::defer(
        [&]() { NodeAllocatorTraits::deallocate(node_alloc, node, 1); });
    NodeAllocatorTraits::construct(node_alloc, node,
                                   std::forward<Args>(args)...);

    deallocate_guard.Cancel();
    return node;
  }

  void DestroyAllNodes() noexcept {
    while (!empty()) {
      UnsafeDestroyTop();
    }
  }
  Allocator alloc_;
  Node *head_ = nullptr;
};

} // namespace jvt
