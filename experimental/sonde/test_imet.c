/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "imet.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

static void u16(uint8_t *p, uint16_t x) { p[0]=x; p[1]=x>>8; }
static void f32(uint8_t *p, float f) {
    uint32_t u; memcpy(&u,&f,4);
    for(unsigned i=0;i<4;i++) p[i]=(uint8_t)(u>>(i*8));
}
static void seal(uint8_t *p, size_t n) { uint16_t c=imet_crc(p,n-2); p[n-2]=c>>8; p[n-1]=c; }
static double phase; static unsigned index_sample, index_bit;
static void bit(imet_decoder_t *d, bool v) {
    ++index_bit;
    while ((uint64_t)index_sample*1200u < (uint64_t)index_bit*8000u) {
        int16_t s=(int16_t)(12000.0*sin(phase));
        phase += 6.283185307179586*(v?1200.0:2200.0)/8000.0;
        if(phase>6.283185307179586)phase-=6.283185307179586;
        imet_feed(d,&s,1,index_sample/8);
        ++index_sample;
    }
}
static void send(imet_decoder_t *d,const uint8_t *p,size_t n) {
    for(unsigned i=0;i<40;i++) bit(d,true);
    for(size_t i=0;i<n;i++) { bit(d,false); for(unsigned b=0;b<8;b++)bit(d,(p[i]>>b)&1); bit(d,true); }
    for(unsigned i=0;i<20;i++)bit(d,true);
}
int main(void) {
    imet_decoder_t d; imet_init(&d);
    uint8_t gps[18]={1,2}, ptu[20]={1,4};
    f32(gps+2,19.5f);f32(gps+6,-98.75f);u16(gps+10,17345);gps[12]=9;gps[13]=12;gps[14]=34;gps[15]=56;seal(gps,sizeof gps);
    u16(ptu+2,42);ptu[4]=0x50;ptu[5]=0xc3;u16(ptu+7,(uint16_t)-1234);u16(ptu+9,5678);ptu[11]=27;seal(ptu,sizeof ptu);
    gps[5]^=1;assert(!imet_packet(&d,gps,sizeof gps,0));gps[5]^=1;
    send(&d,gps,sizeof gps);send(&d,ptu,sizeof ptu);
    assert(d.view.gps_valid && d.view.ptu_valid);
    assert(d.view.lat_e7==195000000 && d.view.lon_e7==-987500000 && d.view.altitude_m==12345 && d.view.satellites==9);
    assert(d.view.frame==42 && d.view.pressure_centi_hpa==50000 && d.view.temperature_centi_c==-1234 &&
        d.view.humidity_centi_pct==5678 && d.view.battery_deciv==27);
    puts("PASS iMet GPS/PTU CRC and 8 kHz AFSK UART loopback");
}
