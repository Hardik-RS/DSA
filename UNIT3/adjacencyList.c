#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node* next;
};

struct Graph {
    int numVertices;
    struct Node** adjList;
    int* visited;
};


struct Graph* createGraph(int vertices) {
    int i;
    struct Graph* graph;

    graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->numVertices = vertices;

    graph->adjList = (struct Node**)malloc(vertices * sizeof(struct Node*));
    graph->visited = (int*)malloc(vertices * sizeof(int));

    for (i = 0; i < vertices; i++) {
        graph->adjList[i] = NULL;
        graph->visited[i] = 0;
    }
    return graph;
}

// Create a node
struct Node* createNode(int v) {
    struct Node* newNode;

    newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;

    return newNode;
}

// Add edge (undirected graph)
void addEdge(struct Graph* graph, int src, int dest) {
    struct Node* newNode;

    // Add dest to src list
    newNode = createNode(dest);
    newNode->next = graph->adjList[src];
    graph->adjList[src] = newNode;

    // Add src to dest list
    newNode = createNode(src);
    newNode->next = graph->adjList[dest];
    graph->adjList[dest] = newNode;
}

// BFS Implementation
void BFS(struct Graph* graph, int startVertex) {
    int queue[100];
    int front = 0;
    int rear = 0;
    int i;
    int currentVertex;
    int adjVertex;
    struct Node* temp;

    for (i = 0; i < graph->numVertices; i++)
        graph->visited[i] = 0;

    graph->visited[startVertex] = 1;
    queue[rear++] = startVertex;

    printf("\nBFS Traversal: ");

    while (front < rear) {
        currentVertex = queue[front++];
        printf("%d ", currentVertex);

        temp = graph->adjList[currentVertex];

        while (temp != NULL) {
            adjVertex = temp->vertex;

            if (!graph->visited[adjVertex]) {
                graph->visited[adjVertex] = 1;
                queue[rear++] = adjVertex;
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

// DFS Util function
void DFSUtil(struct Graph* graph, int vertex) {
    struct Node* temp;
    int connectedVertex;

    graph->visited[vertex] = 1;
    printf("%d ", vertex);

    temp = graph->adjList[vertex];

    while (temp != NULL) {
        connectedVertex = temp->vertex;
        if (!graph->visited[connectedVertex]) {
            DFSUtil(graph, connectedVertex);
        }
        temp = temp->next;
    }
}

// DFS Function
void DFS(struct Graph* graph, int startVertex) {
    int i;

    for (i = 0; i < graph->numVertices; i++)
        graph->visited[i] = 0;

    printf("\nDFS Traversal: ");
    DFSUtil(graph, startVertex);
    printf("\n");
}

int main() {
    int choice;
    int V;
    int E;
    int src;
    int dest;
    int start;
    int i;

    struct Graph* graph = NULL;

    while (1) {
        printf("\n---- MENU ----\n");
        printf("1. Create Graph\n");
        printf("2. BFS Traversal\n");
        printf("3. DFS Traversal\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printf("Enter number of vertices: ");
            scanf("%d", &V);

            graph = createGraph(V);

            printf("Enter number of edges: ");
            scanf("%d", &E);

            for (i = 0; i < E; i++) {
                printf("Enter edge (src dest): ");
                scanf("%d %d", &src, &dest);
                addEdge(graph, src, dest);
            }
            printf("Graph created successfully!\n");
            break;

        case 2:
            if (graph == NULL) {
                printf("Create graph first!\n");
                break;
            }
            printf("Enter starting vertex for BFS: ");
            scanf("%d", &start);
            BFS(graph, start);
            break;

        case 3:
            if (graph == NULL) {
                printf("Create graph first!\n");
                break;
            }
            printf("Enter starting vertex for DFS: ");
            scanf("%d", &start);
            DFS(graph, start);
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice!\n");
        }
    }
    return 0;
}

