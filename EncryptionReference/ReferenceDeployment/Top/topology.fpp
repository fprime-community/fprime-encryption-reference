module ReferenceDeployment {

  # ----------------------------------------------------------------------
  # Symbolic constants for port numbers
  # ----------------------------------------------------------------------

  enum Ports_RateGroups {
    rateGroup1
    rateGroup2
    rateGroup3
  }

  topology ReferenceDeployment {

  # ----------------------------------------------------------------------
  # Subtopology imports
  # ----------------------------------------------------------------------
    import CdhCore.Subtopology
    import ComCcsdsSdls.Subtopology
    import DataProducts.Subtopology
    import FileHandling.Subtopology
    
  # ----------------------------------------------------------------------
  # Instances used in the topology
  # ----------------------------------------------------------------------
    instance chronoTime
    instance rateGroup1
    instance rateGroup2
    instance rateGroup3
    instance rateGroupDriver
    instance systemResources
    instance timer
    instance comDriver
    instance cmdSeq
    instance keyManager
    instance rotByteDecryptor

  # ----------------------------------------------------------------------
  # Pattern graph specifiers
  # ----------------------------------------------------------------------

    command connections instance CdhCore.cmdDisp
    event connections instance CdhCore.events
    telemetry connections instance CdhCore.tlmSend
    text event connections instance CdhCore.textLogger
    health connections instance CdhCore.$health
    param connections instance FileHandling.prmDb
    time connections instance chronoTime

  # ----------------------------------------------------------------------
  # Telemetry packets (only used when TlmPacketizer is used)
  # ----------------------------------------------------------------------

    # include "ReferenceDeploymentPackets.fppi"

  # ----------------------------------------------------------------------
  # Direct graph specifiers
  # ----------------------------------------------------------------------

    connections ComCcsdsSdls_CdhCore {
      # Core events and telemetry to communication queue
      CdhCore.events.PktSend -> ComCcsdsSdls.Subtopology.comPacketQueueIn[ComCcsds.Ports_ComPacketQueue.EVENTS]
      CdhCore.tlmSend.PktSend -> ComCcsdsSdls.Subtopology.comPacketQueueIn[ComCcsds.Ports_ComPacketQueue.TELEMETRY]

      # Router to Command Dispatcher
      ComCcsdsSdls.Subtopology.commandOut -> CdhCore.cmdDisp.seqCmdBuff
      CdhCore.cmdDisp.seqCmdStatus -> ComCcsdsSdls.Subtopology.cmdResponseIn

    }

    connections ComCcsdsSdls_FileHandling {
      # File Downlink to Communication Queue
      FileHandling.fileDownlink.bufferSendOut -> ComCcsdsSdls.Subtopology.bufferQueueIn[ComCcsds.Ports_ComBufferQueue.FILE]
      ComCcsdsSdls.Subtopology.bufferReturnOut[ComCcsds.Ports_ComBufferQueue.FILE] -> FileHandling.fileDownlink.bufferReturn

      # Router to File Uplink
      ComCcsdsSdls.Subtopology.fileUplinkOut -> FileHandling.fileUplink.bufferSendIn
      FileHandling.fileUplink.bufferSendOut -> ComCcsdsSdls.Subtopology.fileUplinkReturnIn
    }

    connections Communications {
      # ComDriver buffer allocations
      comDriver.allocate      -> ComCcsdsSdls.Subtopology.commsBufferGetCallee
      comDriver.deallocate    -> ComCcsdsSdls.Subtopology.commsBufferSendIn

      # ComDriver <-> ComStub (Uplink)
      comDriver.$recv                                -> ComCcsdsSdls.Subtopology.drvReceiveIn
      ComCcsdsSdls.Subtopology.drvReceiveReturnOut   -> comDriver.recvReturnIn

      # ComStub <-> ComDriver (Downlink)
      ComCcsdsSdls.Subtopology.drvSendOut -> comDriver.$send
      comDriver.ready                     -> ComCcsdsSdls.Subtopology.drvConnected
    }

    connections FileHandling_DataProducts {
      # Data Products to File Downlink
      DataProducts.dpCat.fileOut -> FileHandling.fileDownlink.SendFile
      FileHandling.fileDownlink.FileComplete -> DataProducts.dpCat.fileDone
    }

    connections RateGroups {
      # timer to drive rate group
      timer.CycleOut -> rateGroupDriver.CycleIn

      # Rate group 1
      rateGroupDriver.CycleOut[Ports_RateGroups.rateGroup1] -> rateGroup1.CycleIn
      rateGroup1.RateGroupMemberOut[0] -> CdhCore.tlmSend.Run
      rateGroup1.RateGroupMemberOut[1] -> FileHandling.fileDownlink.Run
      rateGroup1.RateGroupMemberOut[2] -> systemResources.run
      rateGroup1.RateGroupMemberOut[3] -> ComCcsdsSdls.Subtopology.comQueueRun
      rateGroup1.RateGroupMemberOut[4] -> ComCcsdsSdls.Subtopology.aggregatorTimeout
      rateGroup1.RateGroupMemberOut[5] -> CdhCore.cmdDisp.run

      # Rate group 2
      rateGroupDriver.CycleOut[Ports_RateGroups.rateGroup2] -> rateGroup2.CycleIn
      rateGroup2.RateGroupMemberOut[0] -> cmdSeq.schedIn

      # Rate group 3
      rateGroupDriver.CycleOut[Ports_RateGroups.rateGroup3] -> rateGroup3.CycleIn
      rateGroup3.RateGroupMemberOut[0] -> CdhCore.$health.Run
      rateGroup3.RateGroupMemberOut[1] -> ComCcsdsSdls.Subtopology.bufferManagerSchedIn
      rateGroup3.RateGroupMemberOut[2] -> DataProducts.dpBufferManager.schedIn
      rateGroup3.RateGroupMemberOut[3] -> DataProducts.dpWriter.schedIn
      rateGroup3.RateGroupMemberOut[4] -> DataProducts.dpMgr.schedIn
    }

    connections CdhCore_cmdSeq {
      # Command Sequencer
      cmdSeq.comCmdOut -> CdhCore.cmdDisp.seqCmdBuff
      CdhCore.cmdDisp.seqCmdStatus -> cmdSeq.cmdResponseIn
    }

    connections SdlsRotByte {
      # SA router port 1 (SA 1) <-> sample ROT-byte decryptor (NOT SECURE)
      ComCcsdsSdls.saRouter.saDecryptOut[SdlsCfg.SaRouterPorts.ROT]       -> rotByteDecryptor.decryptIn
      rotByteDecryptor.decryptOut       -> ComCcsdsSdls.saRouter.saDecryptIn[SdlsCfg.SaRouterPorts.ROT]
      ComCcsdsSdls.saRouter.saDecryptReturnOut[SdlsCfg.SaRouterPorts.ROT] -> rotByteDecryptor.decryptReturnIn
      rotByteDecryptor.bufferReturnOut  -> ComCcsdsSdls.saRouter.saBufferReturnIn[SdlsCfg.SaRouterPorts.ROT]

      # ROT key requests to the file-backed key manager. The downlink encryptor is
      # the ComCcsdsSdls config-module instance (overridden in config/ to the sample
      # ROT-byte encryptor); label downlink frames to match via the sdlsFramer
      # SA_INDEX parameter (set to the ROT SA, 1).
      rotByteDecryptor.keyGet          -> keyManager.keyGet
      ComCcsdsSdls.encryptor.keyGet    -> keyManager.keyGet
    }

    connections ReferenceDeployment {

    }

  }

}
