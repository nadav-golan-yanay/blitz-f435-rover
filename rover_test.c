
#include <stdbool.h>
#include <math.h>
#include <assert.h>
#include <stdio.h>
typedef unsigned timeUs_t;
#define FAST_CODE_NOINLINE
#define MAX(a,b) ((a)>(b)?(a):(b))
static float constrainf(float x,float a,float b){return x<a?a:x>b?b:x;}
#define ARMED 1
#define BOXARM 2
#define ARMING_FLAG(x) testArmed
#define IS_RC_MODE_ACTIVE(x) armSwitch
#define MIXER_BICOPTER 4
#define PWM_TYPE_STANDARD 0
#define THROTTLE 3
#define PITCH 1
#define ROLL 0
static bool testArmed,armSwitch,signal=true,rxok=true,fs=false;
static bool rxIsReceivingSignal(void){return signal;}
static bool failsafeIsReceivingRxData(void){return rxok;}
static bool failsafeIsActive(void){return fs;}
static int getMixerMode(void){return MIXER_BICOPTER;}
static struct {int motorCount;bool feature3dEnabled;float disarmMotorOutput,deadbandMotor3dHigh,deadbandMotor3dLow,motorOutputHigh,motorOutputLow;} mixerRuntime={2,true,1460,1514,1406,2000,1000};
static struct {struct {int motorPwmProtocol;int motorOutputReordering[8];} dev;} mc={{0,{0,1,2,3,4,5,6,7}}};
static struct {int midrc,mincheck;} rc={1500,1050};
static typeof(rc)* rxConfig(void){return &rc;}
static typeof(mc)* motorConfig(void){return &mc;}
static struct {float neutral3d;} fc3d={1460};
static typeof(fc3d)* flight3DConfig(void){return &fc3d;}
static float rcData[4]={1500,1500,1500,1000},motor[8],motor_disarmed[8]={1460,1460};
static void mixTableStock(timeUs_t t){(void)t; if(!testArmed){motor[0]=motor_disarmed[0];motor[1]=motor_disarmed[1];}}
static float roverAxis(float value, float center, float deadband)
{
    const float delta = value - center;
    if (delta > deadband) {
        return constrainf((delta - deadband) / (2000.0f - center - deadband), 0.0f, 1.0f);
    }
    if (delta < -deadband) {
        return -constrainf((-delta - deadband) / (center - 1000.0f - deadband), 0.0f, 1.0f);
    }
    return 0.0f;
}

static float roverPwm(float command)
{
    const float neutral = mixerRuntime.disarmMotorOutput;
    if (command > 0.0f) {
        return mixerRuntime.deadbandMotor3dHigh + command *
            (mixerRuntime.motorOutputHigh - mixerRuntime.deadbandMotor3dHigh);
    }
    if (command < 0.0f) {
        return mixerRuntime.deadbandMotor3dLow + (-command) *
            (mixerRuntime.motorOutputLow - mixerRuntime.deadbandMotor3dLow);
    }
    return neutral;
}

FAST_CODE_NOINLINE void mixTable(timeUs_t currentTimeUs)
{
    static bool linkTripped = false;
    const bool armed = ARMING_FLAG(ARMED);
    const bool linkHealthy = rxIsReceivingSignal() && failsafeIsReceivingRxData() && !failsafeIsActive();
    if (armed && !linkHealthy) {
        linkTripped = true;
    }
    if (!armed && !IS_RC_MODE_ACTIVE(BOXARM) && linkHealthy) {
        linkTripped = false;
    }
    const bool configValid = getMixerMode() == MIXER_BICOPTER && mixerRuntime.motorCount == 2 &&
        mixerRuntime.feature3dEnabled && motorConfig()->dev.motorPwmProtocol == PWM_TYPE_STANDARD &&
        motorConfig()->dev.motorOutputReordering[0] == 0 &&
        motorConfig()->dev.motorOutputReordering[1] == 1 &&
        mixerRuntime.motorOutputLow < mixerRuntime.deadbandMotor3dLow &&
        mixerRuntime.deadbandMotor3dLow < mixerRuntime.disarmMotorOutput &&
        mixerRuntime.disarmMotorOutput < mixerRuntime.deadbandMotor3dHigh &&
        mixerRuntime.deadbandMotor3dHigh < mixerRuntime.motorOutputHigh &&
        rxConfig()->midrc > 1050 && rxConfig()->midrc < 1950;

    if (!configValid) {
        const float stop = motorConfig()->dev.motorPwmProtocol == PWM_TYPE_STANDARD
            ? flight3DConfig()->neutral3d : mixerRuntime.disarmMotorOutput;
        for (int i = 0; i < mixerRuntime.motorCount; i++) {
            motor[i] = stop;
        }
        return;
    }

    // Retain the stock endpoint setup and disarmed motor-test behavior.
    mixTableStock(currentTimeUs);
    if (!armed) {
        return;
    }

    float left = 0.0f;
    float right = 0.0f;
    if (linkHealthy && !linkTripped) {
        const float base = roverAxis(rcData[PITCH], rxConfig()->midrc, 50.0f);
        const float speed = fabsf(base);
        const float steer = roverAxis(rcData[ROLL], rxConfig()->midrc, 30.0f);
        // Keep steering authority at zero drive speed for pivot turns.
        // Full stick pivot is limited to 35% of the configured output range.
        const float turn = steer * (speed + 0.35f * (1.0f - speed));
        left = base + turn;
        right = base - turn;
        const float peak = MAX(fabsf(left), fabsf(right));
        if (peak > 1.0f) {
            left /= peak;
            right /= peak;
        }
    }
    motor[0] = roverPwm(left);
    motor[1] = roverPwm(right);
}


int main(void){
 mixTable(0); assert(motor[0]==1460 && motor[1]==1460);
 motor_disarmed[0]=1560; mixTable(0); assert(motor[0]==1560);
 testArmed=true;armSwitch=true;rcData[1]=2000;rcData[3]=1000;
 mixTable(0);assert(motor[0]==2000 && motor[1]==2000);
 rcData[3]=2000;mixTable(0);assert(motor[0]==2000 && motor[1]==2000);
 rcData[1]=1750;mixTable(0);assert(fabsf(motor[0]-1730)<0.1f && motor[0]==motor[1]);
 rcData[1]=2000;rcData[0]=2000;mixTable(0);assert(motor[0]==2000 && motor[1]==1460);
 rcData[0]=1500;rcData[1]=1000;mixTable(0);assert(motor[0]==1000 && motor[1]==1000);
 rcData[1]=1500;mixTable(0);assert(motor[0]==1460 && motor[1]==1460);
 rcData[0]=2000;mixTable(0);assert(fabsf(motor[0]-1684.1f)<0.1f && fabsf(motor[1]-1263.9f)<0.1f);
 rcData[0]=1000;mixTable(0);assert(fabsf(motor[1]-1684.1f)<0.1f && fabsf(motor[0]-1263.9f)<0.1f);
 rcData[0]=1500;
 rcData[1]=2000;signal=false;mixTable(0);assert(motor[0]==1460 && motor[1]==1460);
 signal=true;mixTable(0);assert(motor[0]==1460 && motor[1]==1460);
 testArmed=false;armSwitch=false;motor_disarmed[0]=1460;mixTable(0);
 testArmed=true;armSwitch=true;mixTable(0);assert(motor[0]==2000 && motor[1]==2000);
 mc.dev.motorOutputReordering[0]=2;mixTable(0);assert(motor[0]==1460 && motor[1]==1460);
 puts("V5 mixer simulation passed");
}
