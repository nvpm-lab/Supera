/**
 * \file SuperaBeamInstrumentation.h
 *
 * \brief Copies ProtoDUNE beam instrumentation (beam::ProtoDUNEBeamEvent) into LArCV products.
 *
 * Products written (both with the configured producer name, default "beam"):
 *
 *  EventTrigger  trigger_<producer>
 *    type    = Cherenkov code CKov0 + 2*CKov1 (0..3), or -1 if there is no beam
 *              instrumentation for this event or it is not matched to the trigger
 *    time_s  = beam instrumentation t0, seconds
 *    time_ns = beam instrumentation t0, nanoseconds
 *
 *  EventParticle particle_<producer>  (one particle if matched, empty otherwise)
 *    momentum = (0, 0, p) with p = RecoBeamMomenta[0] in MeV; p = 0 if no momentum measurement
 *    t        = time of flight (TOF) in ns; -1 if no TOF
 *    pdg_code = 0 (no particle-ID decision is made here)
 *    creation_process = "beam_instrumentation"
 *
 * The beam-instrumentation track list is empty in ProtoDUNE-VD, so no position or direction
 * is stored. Events without the product are kept (type = -1).
 */
#ifndef __SUPERABEAMINSTRUMENTATION_H__
#define __SUPERABEAMINSTRUMENTATION_H__
#include "SuperaBase.h"
#include <string>

namespace larcv {

  class SuperaBeamInstrumentation : public SuperaBase {

  public:
    SuperaBeamInstrumentation(const std::string name = "SuperaBeamInstrumentation");
    ~SuperaBeamInstrumentation() {}

    void configure(const PSet&);
    void initialize();
    bool process(IOManager& mgr);
    void finalize();

  private:
    std::string _beam_producer_label; ///< art label of beam::ProtoDUNEBeamEvent (e.g. "beamevent")
    std::string _output_label;        ///< LArCV producer name for both output products
  };

  class SuperaBeamInstrumentationProcessFactory : public ProcessFactoryBase {
  public:
    SuperaBeamInstrumentationProcessFactory()
    {
      ProcessFactory::get().add_factory("SuperaBeamInstrumentation", this);
    }
    ~SuperaBeamInstrumentationProcessFactory() {}
    ProcessBase* create(const std::string instance_name)
    {
      return new SuperaBeamInstrumentation(instance_name);
    }
  };

}

#endif
