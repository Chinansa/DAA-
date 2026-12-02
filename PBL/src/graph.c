#include <stdio.h>

#define NETWORK_NODES 5
#define INFINITY_DISTANCE 1000000

/* ============================================================
   CYBERSHIELD NETWORK ANALYSIS - DIJKSTRA

   Educational security-network model with non-negative weights.
   The graph demonstrates shortest-path analysis and is not
   automatically generated from the CSV log file.
   ============================================================ */

void dijkstra_demo(void)
{
    /* 0 means there is no direct edge between different nodes. */
    int network[NETWORK_NODES][NETWORK_NODES] = {
        {0, 4, 2, 0, 0},
        {4, 0, 1, 5, 0},
        {2, 1, 0, 8, 10},
        {0, 5, 8, 0, 2},
        {0, 0, 10, 2, 0}
    };

    int distance[NETWORK_NODES];
    int visited[NETWORK_NODES] = {0};
    int previous[NETWORK_NODES];

    /* Initially every node is unreachable from source node 0. */
    for (int node = 0; node < NETWORK_NODES; node++)
    {
        distance[node] = INFINITY_DISTANCE;
        previous[node] = -1;
    }

    distance[0] = 0;

    for (int step = 0; step < NETWORK_NODES; step++)
    {
        int nearest_node = -1;

        /* Select the unvisited node with the smallest distance. */
        for (int node = 0; node < NETWORK_NODES; node++)
        {
            if (!visited[node] &&
                (nearest_node == -1 ||
                 distance[node] < distance[nearest_node]))
            {
                nearest_node = node;
            }
        }

        if (nearest_node == -1 ||
            distance[nearest_node] == INFINITY_DISTANCE)
        {
            break;
        }

        visited[nearest_node] = 1;

        /* Relax every direct edge leaving the selected node. */
        for (int neighbour = 0;
             neighbour < NETWORK_NODES;
             neighbour++)
        {
            int edge_weight = network[nearest_node][neighbour];

            if (edge_weight > 0 && !visited[neighbour])
            {
                int new_distance =
                    distance[nearest_node] + edge_weight;

                if (new_distance < distance[neighbour])
                {
                    distance[neighbour] = new_distance;
                    previous[neighbour] = nearest_node;
                }
            }
        }
    }

    puts("\nIllustrative security-network shortest distances from node 0:");

    for (int node = 0; node < NETWORK_NODES; node++)
    {
        if (distance[node] == INFINITY_DISTANCE)
        {
            printf("Node %d: unreachable\n", node);
        }
        else
        {
            printf("Node %d: distance %d\n", node, distance[node]);
        }
    }

    puts("Dijkstra requires non-negative edge weights.");
    puts("This graph is an educational network model, not inferred from the CSV logs.");

    /* Stored for path reconstruction if that feature is added later. */
    (void)previous;
}
