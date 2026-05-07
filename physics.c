#include "physics.h"
#define G 6.67430e-11 // gravitational constant in m^3 kg^-1 s^-2

//2-bodies acceleration calculation : we just want to check that the bodies are correctly displayed on the screen, and that the camera is correctly set up
void ph_2bodies_acceleration(body_t* body1, body_t* body2, float dt) {
    // formula : a = G * m / r^2, where G is the gravitational constant, m is the mass of the other body, and r is the distance between the two bodies.
    // We will then update the velocity of each body using the formula : v = v + a * dt, where dt is the time step of the simulation.
    // Finally, we will update the position of each body using the formula : x = x + v * dt.

    //Euler method
    // float dx=body2->pos.x - body1->pos.x;
    // float dy=body2->pos.y - body1->pos.y;
    // float r = sqrt(dx*dx + dy*dy);
    // float ax1 = G * body2->mass / (r*r) * dx/r;
    // float ay1 = G * body2->mass / (r*r) * dy/r;
    // float ax2 = G * body1->mass / (r*r) * -dx/r;
    // float ay2 = G * body1->mass / (r*r) * -dy/r;
    // body1->vel.x += ax1 * dt;
    // body1->vel.y += ay1 * dt;
    // body2->vel.x += ax2 * dt;
    // body2->vel.y += ay2 * dt;
    // body1->pos.x += body1->vel.x * dt;
    // body1->pos.y += body1->vel.y * dt;
    // body2->pos.x += body2->vel.x * dt;
    // body2->pos.y += body2->vel.y * dt;
    

    // Verlet method
    float dx=body2->pos.x - body1->pos.x;
    float dy=body2->pos.y - body1->pos.y;
    float r = sqrt(dx*dx + dy*dy);

    float factor_2 = G *  body1->mass / (r*r*r);
    float factor_1 = G *  body2->mass / (r*r*r);
    float ax1 = factor_1 * dx;
    float ay1 = factor_1 * dy;
    float ax2 = factor_2 * -dx;
    float ay2 = factor_2 * -dy;

    body1->pos.x += body1->vel.x * dt + 0.5f * ax1 * dt*dt;
    body1->pos.y += body1->vel.y * dt + 0.5f * ay1 * dt*dt;
    body2->pos.x += body2->vel.x * dt + 0.5f * ax2 * dt*dt;
    body2->pos.y += body2->vel.y * dt + 0.5f * ay2 * dt*dt;

    dx=body2->pos.x - body1->pos.x;
    dy=body2->pos.y - body1->pos.y;
    r = sqrt(dx*dx + dy*dy);
    factor_2 = G *  body1->mass / (r*r*r);
    factor_1 = G *  body2->mass / (r*r*r);
    float ax1_next = factor_1 * dx;
    float ay1_next = factor_1 * dy;
    float ax2_next = factor_2 * -dx;
    float ay2_next = factor_2 * -dy;
    body1->vel.x += 0.5f * (ax1 + ax1_next) * dt;
    body1->vel.y += 0.5f * (ay1 + ay1_next) * dt;
    body2->vel.x += 0.5f * (ax2 + ax2_next) * dt;
    body2->vel.y += 0.5f * (ay2 + ay2_next) * dt;
}

// VERSION NON OPTIMISÉE
// void ph_compute_accelerations(generic_list_t* pbodies) {
//     generic_list_elmt_t* i = generic_list_head(pbodies);
//     int cpt = 0;
//     for(;i!=NULL;i=generic_list_next(i)) {
//         body_t* bi = (body_t*)generic_list_data(i);
//         bi->acc.x=0;
//         bi->acc.y=0;
//         generic_list_elmt_t* j = generic_list_head(pbodies);
//         for(;j!=NULL;j=generic_list_next(j)) {
//             if(i==j) continue;
//             body_t* bj = (body_t*)generic_list_data(j);
//             double dx = bj->pos.x - bi->pos.x;
//             double dy = bj->pos.y - bi->pos.y;
//             double r2 = dx * dx + dy * dy;
//             double r = sqrt(r2);
//             double r3 = r2 * r;

//             double factor = G * bj->mass / r3;

//             bi->acc.x += factor * dx;
//             bi->acc.y += factor * dy;
//             cpt++;
//         }
//     }
//     printf("Number of interactions : %d\n", cpt);
// }

void ph_compute_accelerations(generic_list_t* pbodies) {
    // int cpt = 0;
    // reset acc
    for (generic_list_elmt_t* e = generic_list_head(pbodies); e != NULL; e = generic_list_next(e)) {
        body_t* be = (body_t*)generic_list_data(e);
        be->acc.x = 0.0;
        be->acc.y = 0.0;
        // cpt++;
    }

    // double boucle optimisée
    for (generic_list_elmt_t* i = generic_list_head(pbodies); i != NULL; i = generic_list_next(i)) {
        body_t* bi = (body_t*)generic_list_data(i);


        for (generic_list_elmt_t* j = generic_list_next(i); j != NULL; j = generic_list_next(j)) {
            body_t* bj = (body_t*)generic_list_data(j);

            double dx = bj->pos.x - bi->pos.x;
            double dy = bj->pos.y - bi->pos.y;
            double r2 = dx*dx + dy*dy;
            double r = sqrt(r2);
            double r3 = r2 * r;
            double factor_i = G * bj->mass / r3;
            double factor_j = G * bi->mass / r3;

            // action sur i
            bi->acc.x += factor_i * dx;
            bi->acc.y += factor_i * dy;

            // réaction sur j
            bj->acc.x -= factor_j * dx;
            bj->acc.y -= factor_j * dy;
            // cpt++;
        }
    }
    // printf("Number of interactions : %d\n", cpt);
}

void ph_compute_physics(generic_list_t* pbodies, float dt, float total_time, int trail_length) {
    int n = generic_list_size(pbodies);
    double ax[n], ay[n];

    // acc(t)
    ph_compute_accelerations(pbodies);

    // Store acc
    generic_list_elmt_t* current = generic_list_head(pbodies);
    for (int i = 0; current != NULL; current = generic_list_next(current), i++) {
        body_t* bcurrent = (body_t*)generic_list_data(current);
        ax[i] = bcurrent->acc.x;
        ay[i] = bcurrent->acc.y;
    }

    // pos(t+dt)
    current = generic_list_head(pbodies);
    for (; current!=NULL; current=generic_list_next(current)) {
        body_t* bcurrent = (body_t*)generic_list_data(current);
        bcurrent->pos.x += bcurrent->vel.x * dt + 0.5f * bcurrent->acc.x * dt*dt;
        bcurrent->pos.y += bcurrent->vel.y * dt + 0.5f * bcurrent->acc.y * dt*dt;

        // Update trail
        if((generic_queue_size(&(bcurrent->trail)) >= trail_length)) {
            while (trail_length >0 && generic_queue_size(&(bcurrent->trail)) >= trail_length) {
                void* old_pos;
                generic_queue_dequeue(&(bcurrent->trail), &old_pos);
                free(old_pos);  // Free the old allocated position
            }
        // } else if ((int)total_time/86400%5==0) {
        } 
        if (generic_queue_size(&(bcurrent->trail)) <= trail_length) {
            Vector2* trail_pos = malloc(sizeof(Vector2));
            *trail_pos = bcurrent->pos;
            generic_queue_enqueue(&(bcurrent->trail), trail_pos);
        }
    }

    // // Update trail
    // if((int)total_time/86400%5==0) {
    //     for (generic_list_elmt_t* i = generic_list_head(pbodies); i != NULL; i = generic_list_next(i)) {
    //         body_t* bi = (body_t*)generic_list_data(i);
    //         if (generic_queue_size(&(bi->trail)) >= trail_length) {
    //             void* old_pos;
    //             generic_queue_dequeue(&(bi->trail), &old_pos);
    //             free(old_pos);  // Free the old allocated position
    //         } else {
    //             // Allocate and copy the current position
    //             Vector2* trail_pos = malloc(sizeof(Vector2));
    //             *trail_pos = bi->pos;
    //             generic_queue_enqueue(&(bi->trail), trail_pos);
    //         }
    //     }
    // }

    // acc(t+dt)
    ph_compute_accelerations(pbodies);

    // vel(t+dt)
    current = generic_list_head(pbodies);
    for (int i = 0; current!=NULL; current=generic_list_next(current), i++) {
        body_t* bcurrent = (body_t*)generic_list_data(current);
        bcurrent->vel.x += 0.5f * (ax[i] + bcurrent->acc.x) * dt;
        bcurrent->vel.y += 0.5f * (ay[i] + bcurrent->acc.y) * dt;
    }
}

Vector2 ph_momentum(generic_list_t* pbodies) {
    double px = 0;
    double py = 0;
    generic_list_elmt_t* current = generic_list_head(pbodies);
    for(;current!=NULL;current=generic_list_next(current)) {
        body_t* bcurrent = (body_t*)generic_list_data(current);
        px += bcurrent->mass*bcurrent->vel.x;
        py += bcurrent->mass*bcurrent->vel.y;
    }
    return (Vector2){(float)px,(float)py};
}

double ph_energy(generic_list_t* pbodies) {
    double Ec = 0.0;
    double Ep = 0.0;

    // énergie cinétique
    generic_list_elmt_t* current = generic_list_head(pbodies);
    for (;current != NULL; current=generic_list_next(current)) {
        body_t* bcurrent = (body_t*)generic_list_data(current);
        Ec += 0.5 * bcurrent->mass *(bcurrent->vel.x * bcurrent->vel.x + bcurrent->vel.y * bcurrent->vel.y);
    }

    // énergie potentielle
    generic_list_elmt_t* i = generic_list_head(pbodies);
    for (; i != NULL; i = generic_list_next(i)) {
        body_t* bi = (body_t*)generic_list_data(i);
        generic_list_elmt_t* j = generic_list_next(i);
        for (; j != NULL; j = generic_list_next(j)) {
            body_t* bj = (body_t*)generic_list_data(j);

            double dx = bj->pos.x - bi->pos.x;
            double dy = bj->pos.y - bi->pos.y;
            double r = sqrt(dx*dx + dy*dy);
            
            Ep -= G * (double)bi->mass * (double)bj->mass / r;
        }
    }

    return Ec + Ep ;
}