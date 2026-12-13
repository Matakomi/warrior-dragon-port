;Routines dedicated to external sounds

;SFXQueue is a list of external sound data which is stored in a self-expanding
;queue.  Each block contains data for 16 ready SFX.  The block is
;SFXQueue_SizeOf*16 + 4 bytes long.  If the SampleLocation field is zero,
;then that means the current entry is unused.  The last 4 bytes make up a
;DWORD forward index to the next block.  This is set to zero if there is none.

;Queuing new SFX:
;Check to see if the channel is already empty.  If so, initialize the channel
;with the new SFX.  If it isn't, search through the first queue for an empty
;entry.  If there is one, put the info there.  If there isn't, check if the
;ForwardIndex field is zero.  If not, repeat the process with the next block.
;If so, allocate a new block, zero it out, and store the info in the first
;entry.

;Processing the queue:
;Whenever a wave ends during mixing time, it should search through the
;entire queue to find the first queued wave for that channel and initialize
;it for that channel.  It then has to zero out the entry and then fix the
;queue to remove the holes by making all later entries "fall" into the
;empty slots.

SFXQueue_Channel                equ     0
SFXQueue_SampleLocation         equ     1
SFXQueue_HZ                     equ     5
SFXQueue_Volume                 equ     9
SFXQueue_Pan                    equ     10
SFXQueue_Flags                  equ     11
SFXQueue_LPStart                equ     12
SFXQueue_LPEnd                  equ     16
SFXQueue_SizeOf                 equ     20

dbegin

SFXQueue                db      SFXQueue_SizeOf*16 dup(0)
SFXQueueForwardIndex    dd      0

dend

cbegin


Playback_ChannelSet     proc    near
        InitProc    near

        ;expects 4 parameters in eax, edx, ebx, ecx
        and     eax,255
        mov     edi,MChanRecVol1
        mov     ds:[edi+eax],dl
        mov     edi,MChanRecPan1
        mov     ds:[edi+eax],bl
        IfBlock
        cmp     cl,1
        je      IfEnd
            mov     edi,MChanRecSmp4
            or      word ptr ds:[edi+(eax*2)],128
        IfBlockEnd

        ExitProc
endp

Playback_ChannelGet     proc    near
        InitProc    near

        ;Expects 4 parameters in eax, edx, ebx, ecx
        mov     ebp,eax
        and     eax,255
        mov     edi,MChanRecVol1
        mov     al,ds:[ebp+edi]
        mov     ds:[edx],al
        mov     edi,MChanRecPan1
        mov     al,ds:[ebp+edi]
        mov     ds:[ebx],al
        mov     edi,MChanRecSmp4
        mov     byte ptr ds:[ecx],2
        test    word ptr ds:[edi+(ebp*2)],512
        jz      Quit
        mov     al,ds:[edi+(ebp*2)]
        and     al,64
        shr     al,6
        mov     ds:[ecx],al


        ExitProc

endp

QueueSFX       proc    near
        InitProc    near

        ;expects 8 parameters in eax, edx, ebx, ecx, [ebp] to [ebp+12]

        ;First, look for empty entry
        mov     esi,offset SFXQueue
        mov     edi,16

        LoopBlock
            cmp     dword ptr ds:[esi+SFXQueue_SampleLocation],0
            je      LoopBreak
            add     esi,SFXQueue_SizeOf
            dec     edi
            jnz     LoopBack

            mov     edi,ds:[esi]
            IfBlock
            or      edi,edi
            jnz     IfEnd
                pushl   eax ebx ecx edx esi ebp
                mov     eax,(SFXQueue_SizeOf*16)+4
                call    allocram
                or      eax,eax
                jz      ExitError
                mov     edi,eax
                popl    ebp esi edx ecx ebx eax
                mov     ds:[esi],edi
            IfBlockEnd

            mov     esi,edi
            mov     edi,16
            jmp     LoopBack
        LoopBlockEnd

        ; set the info at esi
        mov     ds:[esi+SFXQueue_Channel],al
        mov     ds:[esi+SFXQueue_SampleLocation],edx
        mov     ds:[esi+SFXQueue_HZ],ebx
        mov     ds:[esi+SFXQueue_Volume],cl
        mov     eax,ds:[ebp]
        mov     ebx,ds:[ebp+4]
        mov     ecx,ds:[ebp+8]
        mov     edx,ds:[ebp+12]
        mov     ds:[esi+SFXQueue_Pan],al
        mov     ds:[esi+SFXQueue_Flags],bl
        mov     ds:[esi+SFXQueue_LPStart],ecx
        mov     ds:[esi+SFXQueue_LPEnd],edx

DefineExitNoError
        xor     eax,eax ;no error
        ExitProc

DefineExitError
        add     esi,24
        mov     eax,1   ;error!
        ExitProc


endp

GetQueuedSFX    proc    near
        InitProc    near

        ;This searches the SFX queue for an SFX matching channel ESI.  If
        ;one is found, it will set the channel records accordingly and set
        ;the carry flag.  If none is found, it will clear the carry flag.

        SaveRegs    eax ebx ecx edx edi ebp

        xor     eax,eax
        mov     edi,offset SFXQueue
        mov     ecx,16
        LoopBlock
            LoopBlock
                IfBlock
                cmp     dword ptr ds:[edi+SFXQueue_SampleLocation],0
                je      IfEnd
                    mov     al,ds:[edi+SFXQueue_Channel]

                    IfBlock
                    cmp     esi,eax
                    jne     IfEnd
                        ; OK, we found an SFX at [edi]!  Now set up the
                        ; channel records according to the information found...

                        ;store location
                        mov     ebx,MChanRecSmp0
                        mov     eax,ds:[edi+SFXQueue_SampleLocation]
                        mov     ds:[ebx+(esi*4)],eax

                        ;store precision location
                        mov     ebx,MChanRecSmp1
                        mov     word ptr ds:[ebx+(esi*2)],0

                        ;store HZ
                        mov     edx,MChanRecFrq2
                        mov     ebx,ds:[edi+SFXQueue_HZ]
                        mov     ds:[edx+(esi*4)],ebx

                        pushl   edi
                        CalcFrq34
                        popl    edi

                        ;store volume
                        mov     ebx,MChanRecVol1
                        mov     al,ds:[edi+SFXQueue_Volume]
                        mov     ds:[ebx+esi],al

                        ;store panning
                        mov     ebx,MChanRecPan1
                        mov     al,ds:[edi+SFXQueue_Pan]
                        mov     ds:[ebx+esi],al

                        ;store flags
                        xor     eax,eax
                        mov     al,ds:[edi+SFXQueue_Flags]
                        or      ax,512
                        mov     ebx,MChanRecSmp4
                        mov     ds:[ebx+(esi*2)],ax

                        mov     ecx,ds:[edi+SFXQueue_LPStart]
                        mov     edx,ds:[edi+SFXQueue_LPEnd]

                        mov     eax,ds:[edi+SFXQueue_SampleLocation]
                        add     eax,edx
                        mov     ebx,MChanRecSmp3
                        mov     ds:[ebx+(esi*4)],eax
                        mov     ebx,MChanRecSmp2
                        sub     edx,ecx
                        mov     ds:[ebx+(esi*4)],edx

                        ;Now, erase this entry
                        mov     dword ptr ds:[edi+SFXQueue_SampleLocation],0

                        call    SFXFallQueue

                        stc
                        ExitProc

                    IfBlockEnd

                IfBlockEnd
                add     edi,SFXQueue_SizeOf
                dec     ecx
                jnz     LoopBack
            LoopBlockEnd

            IfBlock
            cmp     dword ptr ds:[edi],0
            jne     IfEnd
                clc
                ExitProc
            IfBlockEnd

            mov     edi,ds:[edi]
            mov     ecx,16
            jmp     LoopBack

        LoopBlockEnd

endp

SFXFallQueue    proc    near
        InitProc    near

        ;This causes empty slots in the SFX queue to be sent to the end.

        ;ESI is read location, EBX is entries left in this block for read
        ;EDI is write location, EDX is entries left in this block for write

        ;   pseudocode

        ;Nudge proc
        ;  This procedure will check if ESI/EBX pair is pointing to an unused
        ;  entry.  If it is, it will seek up to a used entry.  If it runs out
        ;  of space it will return with carry set meaning "finished".
        ;  After ESI is pointing to a used entry, it will check if EDI is
        ;  pointing to a used entry.  If it is, it will seek up to an unused
        ;  entry.  The trick is that for every used entry that EDI skips over,
        ;  it nudges ESI up also (ESI skipping unused entries). If either of
        ;  these two run out of space, the routine quits.

        ;       init ESI/EBX and EDI/EDX pairs.
        ;       Seek ESI/EBX to first empty slot
        ;loop:
        ;       call Nudge
        ;       JC quit
        ;       copy an entry from ESI to EDI
        ;       clear event at ESI
        ;       goto loop

        mov     esi,offset SFXQueue
        mov     edi,esi
        mov     ebx,16
        mov     edx,ebx

        LoopBlock
            call    SFXFallQueue_Nudge
            jc      Quit
            pushl   esi edi
            mov     ecx,SFXQueue_SizeOf
            rep     movsb
            popl    edi esi
            mov     dword ptr ds:[esi+SFXQueue_SampleLocation],0
            add     esi,SFXQueue_SizeOf

            IfBlock
            dec     ebx
            jnz     IfEnd
                mov     ebx,16
                mov     esi,ds:[esi]
                or      esi,esi
                jz      Quit
            IfBlockEnd

            add     edi,SFXQueue_SizeOf
            IfBlock
            dec     edx
            jnz     IfEnd
                mov     edx,16
                mov     edi,ds:[edi]
                or      edi,edi
                jz      Quit
            IfBlockEnd

            jmp     LoopBack
        LoopBlockEnd

        ExitProc

endp

SFXFallQueue_Nudge  proc    near
        InitProc    near

        ;advance ESI/EBX until a used entry is found

        LoopBlock
            cmp     dword ptr ds:[esi+SFXQueue_SampleLocation],0
            jne     LoopBreak
            add     esi,SFXQueue_SizeOf
            dec     ebx
            jnz     LoopBack
            mov     ebx,16
            mov     esi,ds:[esi]
            or      esi,esi
            jz      ExitError
            jmp     LoopBack
        LoopBlockEnd

        LoopBlock
            cmp     dword ptr ds:[edi+SFXQueue_SampleLocation],0
            je      ExitNoError
            ;nudge up EDI and then call SFXQueue_SeekUpList
            add     edi,SFXQueue_SizeOf
            IfBlock
            dec     edx
            jnz     IfEnd
                mov     edx,16
                mov     edi,ds:[edi]
                or      edi,edi
                jz      ExitError
            IfBlockEnd
            call    SFXQueue_SeekUpList
            jc      ExitError
            jmp     LoopBack
        LoopBlockEnd


DefineExitNoError
        clc
        ExitProc

DefineExitError
        stc
        ExitProc

endp

SFXQueue_SeekUpList     proc    near
        InitProc    near

        ;Cause ESI to seek up to next used entry, skipping unused entries

        add     esi,SFXQueue_SizeOf
        IfBlock
        dec     ebx
        jnz     IfEnd
            mov     ebx,16
            mov     esi,ds:[esi]
            or      esi,esi
            jz      ExitError
        IfBlockEnd

        LoopBlock
            LoopBlock
                cmp     dword ptr ds:[esi+SFXQueue_SampleLocation],0
                jne     ExitNoError
                add     esi,SFXQueue_SizeOf
                dec     ebx
                jnz     LoopBack
            LoopBlockEnd
            mov     ebx,16
            mov     esi,ds:[esi]
            or      esi,esi
            jz      ExitError
            jmp     LoopBack
        LoopBlockEnd


DefineExitNoError
        clc
        ExitProc

DefineExitError
        stc
        ExitProc


endp

cend
