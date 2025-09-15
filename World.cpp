#include "World.h"
#include "Quad.h"
#include "Vec3.h"
#include <cstdio>
#include <unordered_map>
World::World(): gen(rd()), dist(-1.0f, 1.0f){
    Node::nodes = &manager.nodes;
    manager.addNode(9,0,5);
    manager.addNode(10,0,1);
    manager.addNode(3,0,4);

    manager.addNode(12,0,8);
    manager.addNode(15,0,6);
    manager.addNode(6,0,7);

    manager.buildQuadtree();
    manager.nodes[0].addConnections(&manager.nodes[2],&manager.nodes[1]);
    manager.nodes[1].addConnections(&manager.nodes[2],&manager.nodes[0]);
    manager.nodes[2].addConnections(&manager.nodes[0],&manager.nodes[1]);

    manager.nodes[3].addConnections(&manager.nodes[5],&manager.nodes[4]);
    manager.nodes[4].addConnections(&manager.nodes[5],&manager.nodes[3]);
    manager.nodes[5].addConnections(&manager.nodes[3],&manager.nodes[4]);
    this->setVertices();
    spawnIndex = manager.nodes.size()-1;
    printf("WORLD INITED\n");
}
void World::doSpawn(){
    spawnNode(manager.nodes[spawnIndex]);
}
void World::advanceSpawnIndex(){
    spawnIndex--;
    if(spawnIndex < 0)
        spawnIndex = manager.nodes.size()-1;
}
void World::spawnNode(Node& n){
    std::cout<<"SPAWN NODE: ";
    n.print();
    if(n.connections.size() == 0){
        std::cerr<<"NODE HAS NO CONNECTIONS\n";
        return;
    }

    Node spawnPoint = this->createSpawnPoint(n);
    Vec3 offset =  Vec3(1,0,1) * spawnRange;
    topSpawnCorner = spawnPoint.pos + offset;
    bottomSpawnCorner= spawnPoint.pos - offset;
    Node top = Node((topSpawnCorner),0);
    Node bottom = Node((bottomSpawnCorner),0);
}
Node World::createSpawnPoint(Node& n){
    auto it = n.connections.begin();
    Node other = **it;
    Vec3 spawnLine = n.pos - other.pos;
    spawnRay = new Node::Ray{nullptr,n.pos + spawnLine * .5, spawnLine};
    //for(int i = 0; i < 100; i++)
        //testSpawns.push_back(Node(spawnOrigin + offset * dist(gen),manager.nodes.size()));
    //topConCorner = spawnOrigin + offset + originPoint.pos;
    //topConCorner = spawnOrigin - offset + originPoint.pos;
    //Node spawnPoint = Node(Vec3(0,0,0),manager.nodes.size());
    this->spawnPoint = n;
    return spawnPoint;
}

void World::addSpawnPointToWorld(Node& spawnPoint,const Node& top,const Node& bottom){

        printf("point added:");
        spawnPoint.print();
    auto found = manager.rangeSearch(bottom, top);
    //std::cout<<found.size()<<" <- Num nodes Found\n";
    //std::cout<<"SPAWN POINT: ";
    std::cout<<"SPAWN POINT: ";
    spawnPoint.pos.print();
    //std::cout<<&Node::getId_map()<<"   "<<Node::getId_map()[0][1].size()<<" WC\n";
    auto foundLines = spawnPoint.connectToArea(found);
    if(foundLines[0].size() != 0){
        std::cout<<"ADDED\n";
        this->lines = foundLines[1];
        manager.addNode(spawnPoint);
    }
    advanceSpawnIndex();
    setVertices();

}

void World::addPoint(){
    addSpawnPointToWorld(spawnPoint,Node(topSpawnCorner,0), Node(bottomSpawnCorner,0));
}
void World::setVertices(){
    indices.clear();
    for(const auto& outer : Node::getId_map()){
        for(const auto& inner : outer.second){
            for(int index : inner.second){
                indices.push_back(outer.first);
                indices.push_back(inner.first);
                indices.push_back(index);
                //std::cout<<"TRI: "<<outer.first<<"-"<<inner.first<<"-"<<index<<"\n";
            }
        }
    }
    //std::cout<<"LEN INDEICES: "<<indices.size()<<"\n";
    //std::cout<<"LEN VERTEXES: "<<manager.vertices.size()<<"\n";
}
