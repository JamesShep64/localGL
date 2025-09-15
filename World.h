#pragma once
#include "Quad.h"
#include "glm/glm/ext/vector_float3.hpp"
#include <vector>
#include <random>


class World{
public:
  World();
  NodeQuadManager manager;
  std::vector<uint> indices;
  std::vector<Node> testSpawns;
  Node::Ray* spawnRay = new Node::Ray{nullptr, Vec3(0,0,0), Vec3(0,0,0)};
  void spawnNode(Node& n);
  void doSpawn();
  void addPoint();

  Vec3 topSpawnCorner = Vec3(0,0,0);
  Vec3 bottomSpawnCorner = Vec3(0,0,0);
  Vec3 topConCorner = Vec3(0,0,0);
  Vec3 bottomConCorner = Vec3(0,0,0);
  Node spawnPoint = Node(Vec3(0,0,0),0);
  Node originPoint = Node(Vec3(0,0,0),0);
  std::vector<Node::Ray> lines;
private:
  float spawnRange = 10;
  float spawnDisplance = 10;
  int spawnIndex;
  void setVertices();
  Node createSpawnPoint(Node& n);
  void advanceSpawnIndex();
  void addSpawnPointToWorld(Node& spawnPoint,const Node& top,const Node& bottom);
  std::random_device rd;
  std::mt19937 gen;
  std::uniform_real_distribution<float> dist;
};
