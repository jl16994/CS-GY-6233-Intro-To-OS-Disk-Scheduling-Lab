#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define QUEUEMAX 100

struct RCB {
    int request_id;
    int arrival_timestamp;
    int cylinder;
    int address;
    int process_id;
};

struct RCB NULLRCB = {0, 0, 0, 0, 0};

// FCFS - Handle Request Arrival
struct RCB handle_request_arrival_fcfs(struct RCB request_queue[QUEUEMAX], 
                                      int *queue_cnt, struct RCB current_request, 
                                      struct RCB new_request, int timestamp) {
    
    // If disk is free (no current request being serviced)
    if (current_request.request_id == NULLRCB.request_id) {
        return new_request;
    }
    
    // Otherwise, add new request to queue and return current request
    request_queue[*queue_cnt] = new_request;
    (*queue_cnt)++;
    return current_request;
}

// FCFS - Handle Request Completion
struct RCB handle_request_completion_fcfs(struct RCB request_queue[QUEUEMAX], 
                                         int *queue_cnt) {
    
    // If queue is empty, return NULLRCB
    if (*queue_cnt == 0) {
        return NULLRCB;
    }
    
    // Find request with earliest arrival time
    int earliest_index = 0;
    for (int i = 1; i < *queue_cnt; i++) {
        if (request_queue[i].arrival_timestamp < request_queue[earliest_index].arrival_timestamp) {
            earliest_index = i;
        }
    }
    
    // Remove and return the earliest request
    struct RCB next_request = request_queue[earliest_index];
    
    // Shift remaining elements
    for (int i = earliest_index; i < *queue_cnt - 1; i++) {
        request_queue[i] = request_queue[i + 1];
    }
    (*queue_cnt)--;
    
    return next_request;
}

// SSTF - Handle Request Arrival
struct RCB handle_request_arrival_sstf(struct RCB request_queue[QUEUEMAX], 
                                      int *queue_cnt, struct RCB current_request, 
                                      struct RCB new_request, int timestamp) {
    
    // If disk is free (no current request being serviced)
    if (current_request.request_id == NULLRCB.request_id) {
        return new_request;
    }
    
    // Otherwise, add new request to queue and return current request
    request_queue[*queue_cnt] = new_request;
    (*queue_cnt)++;
    return current_request;
}

// SSTF - Handle Request Completion
struct RCB handle_request_completion_sstf(struct RCB request_queue[QUEUEMAX], 
                                         int *queue_cnt, int current_cylinder) {
    
    // If queue is empty, return NULLRCB
    if (*queue_cnt == 0) {
        return NULLRCB;
    }
    
    // Find request with closest cylinder
    int closest_index = -1;
    int min_distance = INT_MAX;
    int earliest_timestamp = INT_MAX;
    
    for (int i = 0; i < *queue_cnt; i++) {
        int distance = abs(request_queue[i].cylinder - current_cylinder);
        
        if (distance < min_distance) {
            min_distance = distance;
            earliest_timestamp = request_queue[i].arrival_timestamp;
            closest_index = i;
        } else if (distance == min_distance) {
            // If multiple requests have same distance, pick earliest arrival
            if (request_queue[i].arrival_timestamp < earliest_timestamp) {
                earliest_timestamp = request_queue[i].arrival_timestamp;
                closest_index = i;
            }
        }
    }
    
    // Remove and return the selected request
    struct RCB next_request = request_queue[closest_index];
    
    // Shift remaining elements
    for (int i = closest_index; i < *queue_cnt - 1; i++) {
        request_queue[i] = request_queue[i + 1];
    }
    (*queue_cnt)--;
    
    return next_request;
}

// LOOK - Handle Request Arrival
struct RCB handle_request_arrival_look(struct RCB request_queue[QUEUEMAX], 
                                      int *queue_cnt, struct RCB current_request, 
                                      struct RCB new_request, int timestamp) {
    
    // If disk is free (no current request being serviced)
    if (current_request.request_id == NULLRCB.request_id) {
        return new_request;
    }
    
    // Otherwise, add new request to queue and return current request
    request_queue[*queue_cnt] = new_request;
    (*queue_cnt)++;
    return current_request;
}

// LOOK - Handle Request Completion
struct RCB handle_request_completion_look(struct RCB request_queue[QUEUEMAX], 
                                         int *queue_cnt, int current_cylinder, 
                                         int scan_direction) {
    
    // If queue is empty, return NULLRCB
    if (*queue_cnt == 0) {
        return NULLRCB;
    }
    
    int selected_index = -1;
    
    // First, check if there are requests at current cylinder
    for (int i = 0; i < *queue_cnt; i++) {
        if (request_queue[i].cylinder == current_cylinder) {
            if (selected_index == -1 || 
                request_queue[i].arrival_timestamp < request_queue[selected_index].arrival_timestamp) {
                selected_index = i;
            }
        }
    }
    
    // If no request at current cylinder, look for requests in scan direction
    if (selected_index == -1) {
        if (scan_direction == 1) { // Moving towards higher cylinders
            // Look for requests with cylinders >= current_cylinder
            int closest_index = -1;
            int min_distance = INT_MAX;
            
            for (int i = 0; i < *queue_cnt; i++) {
                if (request_queue[i].cylinder >= current_cylinder) {
                    int distance = request_queue[i].cylinder - current_cylinder;
                    if (distance < min_distance) {
                        min_distance = distance;
                        closest_index = i;
                    } else if (distance == min_distance) {
                        // If same distance, pick earliest arrival
                        if (request_queue[i].arrival_timestamp < request_queue[closest_index].arrival_timestamp) {
                            closest_index = i;
                        }
                    }
                }
            }
            
            // If no requests in current direction, look in opposite direction
            if (closest_index == -1) {
                closest_index = 0;
                min_distance = abs(request_queue[0].cylinder - current_cylinder);
                
                for (int i = 1; i < *queue_cnt; i++) {
                    int distance = abs(request_queue[i].cylinder - current_cylinder);
                    if (distance < min_distance) {
                        min_distance = distance;
                        closest_index = i;
                    } else if (distance == min_distance) {
                        // If same distance, pick earliest arrival
                        if (request_queue[i].arrival_timestamp < request_queue[closest_index].arrival_timestamp) {
                            closest_index = i;
                        }
                    }
                }
            }
            
            selected_index = closest_index;
            
        } else { // scan_direction == 0, Moving towards lower cylinders
            // Look for requests with cylinders <= current_cylinder
            int closest_index = -1;
            int min_distance = INT_MAX;
            
            for (int i = 0; i < *queue_cnt; i++) {
                if (request_queue[i].cylinder <= current_cylinder) {
                    int distance = current_cylinder - request_queue[i].cylinder;
                    if (distance < min_distance) {
                        min_distance = distance;
                        closest_index = i;
                    } else if (distance == min_distance) {
                        // If same distance, pick earliest arrival
                        if (request_queue[i].arrival_timestamp < request_queue[closest_index].arrival_timestamp) {
                            closest_index = i;
                        }
                    }
                }
            }
            
            // If no requests in current direction, look in opposite direction
            if (closest_index == -1) {
                closest_index = 0;
                min_distance = abs(request_queue[0].cylinder - current_cylinder);
                
                for (int i = 1; i < *queue_cnt; i++) {
                    int distance = abs(request_queue[i].cylinder - current_cylinder);
                    if (distance < min_distance) {
                        min_distance = distance;
                        closest_index = i;
                    } else if (distance == min_distance) {
                        // If same distance, pick earliest arrival
                        if (request_queue[i].arrival_timestamp < request_queue[closest_index].arrival_timestamp) {
                            closest_index = i;
                        }
                    }
                }
            }
            
            selected_index = closest_index;
        }
    }
    
    // Remove and return the selected request
    struct RCB next_request = request_queue[selected_index];
    
    // Shift remaining elements
    for (int i = selected_index; i < *queue_cnt - 1; i++) {
        request_queue[i] = request_queue[i + 1];
    }
    (*queue_cnt)--;
    
    return next_request;
}