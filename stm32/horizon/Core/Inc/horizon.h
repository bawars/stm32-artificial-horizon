#ifndef HORIZON_H
#define HORIZON_H

void horizon_init(void);
void horizon_tare(float current_roll_deg, float current_pitch_deg);
void horizon_render(float raw_roll_deg, float raw_pitch_deg);

#endif /* HORIZON_H */