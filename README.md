# LRU_Cache_Implementation
LRU cache implementation using LinkedList in C, demonstrating page replacement algorithm

/*
Project: LRU implementation using LinkedList data structure.

Description:
LRU stands for Least Recently Used.
It's a cache replacement algorithm that remove the least recently accessed item
when the cache reaches its capacity. The idea is based on the principle that
things used recently are more likely to be used again soon.

How it works in Operating System:
- The system maintains a list (or queue) of cached items ordered by their usage.
- When a new item needs to be added:
  - If the cache is full, the least recently used item (at the end of the list) is removed.
  - The new item is added to the front (most recently used).
- When an item is accessed:
  - It is moved to the front of the list to mark it as recently used.
*/
