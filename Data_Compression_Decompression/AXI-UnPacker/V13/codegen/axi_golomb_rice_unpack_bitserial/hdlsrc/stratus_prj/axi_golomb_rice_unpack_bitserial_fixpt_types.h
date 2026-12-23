#pragma once

#include "cynw_fixed.h"

class ifin_t {
public:
  sc_uint< 32 > tdata_in;
  bool tvalid_in;
  bool tlast_in;
  sc_uint< 4 > k_in;
  bool reset_1;

  inline ifin_t & operator=( const ifin_t & obj ) {
    tdata_in = obj.tdata_in;
    tvalid_in = obj.tvalid_in;
    tlast_in = obj.tlast_in;
    k_in = obj.k_in;
    reset_1 = obj.reset_1;
    return *this;
  }

  inline void set_tdata_in( const sc_uint< 32 > (&in_tdata_in) ) {
    tdata_in = in_tdata_in;
  }

  inline void set_tvalid_in( const bool (&in_tvalid_in) ) {
    tvalid_in = in_tvalid_in;
  }

  inline void set_tlast_in( const bool (&in_tlast_in) ) {
    tlast_in = in_tlast_in;
  }

  inline void set_k_in( const sc_uint< 4 > (&in_k_in) ) {
    k_in = in_k_in;
  }

  inline void set_reset_1( const bool (&in_reset_1) ) {
    reset_1 = in_reset_1;
  }

  inline bool operator==( const ifin_t & obj ) {
    if( ! ( tdata_in == obj.tdata_in ) ) return( false );
    if( ! ( tvalid_in == obj.tvalid_in ) ) return( false );
    if( ! ( tlast_in == obj.tlast_in ) ) return( false );
    if( ! ( k_in == obj.k_in ) ) return( false );
    if( ! ( reset_1 == obj.reset_1 ) ) return( false );
    return( true );
  }
};

inline void sc_trace( sc_trace_file* tf,
                      const ifin_t & obj,
                      const std::string name )
{
  sc_trace( tf, obj.tdata_in, name + std::string("tdata_in") );
  sc_trace( tf, obj.tvalid_in, name + std::string("tvalid_in") );
  sc_trace( tf, obj.tlast_in, name + std::string("tlast_in") );
  sc_trace( tf, obj.k_in, name + std::string("k_in") );
  sc_trace( tf, obj.reset_1, name + std::string("reset_1") );
}

inline ostream & operator<<( ostream & os, const ifin_t & obj )
{
#ifndef STRATUS_HLS
  os << "operator<< not implemented for type ifin_t!";
#endif
  return( os );
}



class ifout_t {
public:
  sc_uint< 11 > u_rec;
  bool u_valid;
  bool tready_out;
  bool saw_tlast;

  inline ifout_t & operator=( const ifout_t & obj ) {
    u_rec = obj.u_rec;
    u_valid = obj.u_valid;
    tready_out = obj.tready_out;
    saw_tlast = obj.saw_tlast;
    return *this;
  }

  inline void set_u_rec( const sc_uint< 11 > (&in_u_rec) ) {
    u_rec = in_u_rec;
  }

  inline void set_u_valid( const bool (&in_u_valid) ) {
    u_valid = in_u_valid;
  }

  inline void set_tready_out( const bool (&in_tready_out) ) {
    tready_out = in_tready_out;
  }

  inline void set_saw_tlast( const bool (&in_saw_tlast) ) {
    saw_tlast = in_saw_tlast;
  }

  inline bool operator==( const ifout_t & obj ) {
    if( ! ( u_rec == obj.u_rec ) ) return( false );
    if( ! ( u_valid == obj.u_valid ) ) return( false );
    if( ! ( tready_out == obj.tready_out ) ) return( false );
    if( ! ( saw_tlast == obj.saw_tlast ) ) return( false );
    return( true );
  }
};

inline void sc_trace( sc_trace_file* tf,
                      const ifout_t & obj,
                      const std::string name )
{
  sc_trace( tf, obj.u_rec, name + std::string("u_rec") );
  sc_trace( tf, obj.u_valid, name + std::string("u_valid") );
  sc_trace( tf, obj.tready_out, name + std::string("tready_out") );
  sc_trace( tf, obj.saw_tlast, name + std::string("saw_tlast") );
}

inline ostream & operator<<( ostream & os, const ifout_t & obj )
{
#ifndef STRATUS_HLS
  os << "operator<< not implemented for type ifout_t!";
#endif
  return( os );
}



