#pragma once

#include <vector>
#include <functional>
#include <algorithm>

#include "heap.hpp"

namespace cs251 {

    struct Edge {
        int to;
        double timeRegular;     // required (non-negative)
        double timeBoosted;     // if < 0, booster is NOT available on this edge

        Edge(int to, double w, double wb = -1.0)
            : to(to), timeRegular(w), timeBoosted(wb) {}

        bool hasBoost() const { return timeBoosted >= 0.0; }
    };

    using Adj = std::vector<std::vector<Edge>>; // adjacency list

    struct PathResult {
        double bestTime = std::numeric_limits<double>::infinity();
        std::vector<int> pathNodes;         // sequence of node ids from start -> ... -> last checkpoint
        std::vector<int> usedBoostEdge;     // per-edge flag aligned with pathNodes transitions
        bool reachable = false;
    };

    PathResult constrained_shortest_path(
        const Adj &adj,
        const std::vector<int> &checkpoints,
        int K,
        int start
    ) {
        PathResult result;
        int n = adj.size();
        
        if (checkpoints.empty()) {
            result.reachable = true;
            result.bestTime = 0.0;
            result.pathNodes.push_back(start);

            return result;
        }
        
        int numCheckpoints = checkpoints.size();
        int kPlus1 = K + 1;
        int cpPlus1 = numCheckpoints + 1;
        int stateSize = cpPlus1 * kPlus1;
        int totalStates = n * stateSize;
        
        std::vector<double> dist(totalStates, std::numeric_limits<double>::infinity());
        std::vector<int> pred(totalStates, -1);
        std::vector<int> predBoost(totalStates, 0);
        std::vector<bool> visited(totalStates, false);
        
        int startState = start * stateSize;
        dist[startState] = 0.0;
        
        MinHeap pq(dist, totalStates);
        pq.push(startState);
        
        int targetFinal = checkpoints[numCheckpoints - 1];
        
        while (!pq.empty()) {
            int u = pq.pop();
            
            if (visited[u]) {
                continue;
            }

            visited[u] = true;
            
            int node = u / stateSize;
            int remainder = u % stateSize;
            int cpIdx = remainder / kPlus1;
            int boosts = remainder % kPlus1;
            
            if (cpIdx == numCheckpoints - 1 && node == targetFinal) {
                result.reachable = true;
                result.bestTime = dist[u];
                
                std::vector<int> path;
                std::vector<int> boostFlags;
                int curr = u;
                
                while (pred[curr] != -1) {
                    path.push_back(curr / stateSize);
                    boostFlags.push_back(predBoost[curr]);
                    curr = pred[curr];
                }

                path.push_back(start);
                boostFlags.push_back(0);
                
                std::reverse(path.begin(), path.end());
                std::reverse(boostFlags.begin(), boostFlags.end());
                
                result.pathNodes = path;
                result.usedBoostEdge = boostFlags;
                
                return result;
            }
            
            double du = dist[u];
            int nextCpIdx = (node == checkpoints[cpIdx]) ? cpIdx + 1 : cpIdx;
            int offset = nextCpIdx * kPlus1 + boosts;
            int offsetBoosted = offset + 1;
            bool canBoost = (boosts < K);
            
            const std::vector<Edge> &edges = adj[node];
            int edgeCount = edges.size();
            
            for (int i = 0; i < edgeCount; i++) {
                const Edge &e = edges[i];
                int toBase = e.to * stateSize;
                int v = toBase + offset;
                
                if (!visited[v]) {
                    double dv = du + e.timeRegular;

                    if (dv < dist[v]) {
                        dist[v] = dv;
                        pred[v] = u;
                        predBoost[v] = 0;
                        pq.push(v);
                    }
                }
                
                if (!canBoost) {
                    continue;
                }

                if (e.timeBoosted < 0.0) {
                    continue;
                }
                
                int vb = toBase + offsetBoosted;

                if (visited[vb]) {
                    continue;
                }
                
                double dvb = du + e.timeBoosted;
                
                if (dvb >= dist[vb]) {
                    continue;
                }
                
                dist[vb] = dvb;
                pred[vb] = u;
                predBoost[vb] = 1;
                pq.push(vb);
            }
        }
        
        return result;
    }

    void add_edge_undirected(Adj &adj, int u, int v, double w, double wBoost = -1.0) {
        adj[u].emplace_back(v, w, wBoost);
        adj[v].emplace_back(u, w, wBoost);
    }
} // namespace cs251