#ifndef __SUPERABEAMINSTRUMENTATION_CXX__
#define __SUPERABEAMINSTRUMENTATION_CXX__

#include "SuperaBeamInstrumentation.h"
#include "larcv/core/DataFormat/EventParticle.h"
#include "larcv/core/DataFormat/EventTrigger.h"
#include "dunecore/DuneObj/ProtoDUNEBeamEvent.h"
#include "art/Framework/Principal/Handle.h"

namespace larcv {

  static SuperaBeamInstrumentationProcessFactory __global_SuperaBeamInstrumentationProcessFactory__;

  SuperaBeamInstrumentation::SuperaBeamInstrumentation(const std::string name) : SuperaBase(name) {}

  void SuperaBeamInstrumentation::configure(const PSet& cfg)
  {
    SuperaBase::configure(cfg);
    _beam_producer_label = cfg.get<std::string>("BeamEventProducer", "beamevent");
    _output_label = cfg.get<std::string>("OutputProducer", "beam");
  }

  void SuperaBeamInstrumentation::initialize() { SuperaBase::initialize(); }

  bool SuperaBeamInstrumentation::process(IOManager& mgr)
  {
    SuperaBase::process(mgr);

    auto& trig = mgr.get_data<larcv::EventTrigger>(_output_label);
    auto& part = mgr.get_data<larcv::EventParticle>(_output_label);
    trig.id(0);
    trig.type(static_cast<unsigned int>(-1)); // reads back as int -1: no (matched) beam instrumentation

    auto const* ev = GetEvent();
    art::Handle<std::vector<beam::ProtoDUNEBeamEvent>> handle;
    ev->getByLabel(_beam_producer_label, handle);
    if (!handle.isValid() || handle->empty()) {
      LARCV_INFO() << "No beam::ProtoDUNEBeamEvent with label " << _beam_producer_label
                   << "; writing type -1" << std::endl;
      return true; // keep the event
    }

    auto const& bi = handle->front();
    trig.time_s((unsigned long long)bi.GetT0Sec());
    trig.time_ns((unsigned int)bi.GetT0Nano());

    if (!bi.CheckIsMatched()) {
      LARCV_INFO() << "Beam instrumentation not matched to this trigger; writing type -1"
                   << std::endl;
      return true;
    }

    int ck0 = bi.GetCKov0Status() > 0 ? 1 : 0;
    int ck1 = bi.GetCKov1Status() > 0 ? 1 : 0;
    trig.type(static_cast<unsigned int>(ck0 + 2 * ck1));

    auto const& moms = bi.GetRecoBeamMomenta(); // GeV
    double p_mev = (!moms.empty() && moms.front() > 0) ? moms.front() * 1.e3 : 0.;
    double tof = bi.GetTOF() > 0 ? bi.GetTOF() : -1.; // ns; 0 means no TOF

    larcv::Particle p;
    p.id(0);
    p.pdg_code(0);
    p.momentum(0., 0., p_mev);
    p.position(0., 0., 0., tof);
    p.creation_process("beam_instrumentation");
    part.emplace_back(std::move(p));

    LARCV_INFO() << "Beam instrumentation: CKov code " << ck0 + 2 * ck1 << ", p " << p_mev
                 << " MeV, TOF " << tof << " ns" << std::endl;
    return true;
  }

  void SuperaBeamInstrumentation::finalize() {}
}

#endif
