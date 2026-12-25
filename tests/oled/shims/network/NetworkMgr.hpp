#pragma once
struct FakeNetwork { bool IsConnected() { return true; } };
inline FakeNetwork NetworkMgr;
