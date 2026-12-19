// src: reasoned opus_repacketizer_out_range forwards rcx/rdx/r8/r9 and the stack maxlen argument to the range implementation at 0x140053ee0 with both trailing flags zero; the callee reads begin/end from edx/r8d, data from r9, maxlen/self-delimiting/pad flags from stack args 5-7
struct OpusRepacketizer;

int opus_repacketizer_out_range_impl(OpusRepacketizer* repacketizer, int begin, int end, unsigned char* data, int maxlen, int self_delimiting, int pad_to_maxlen);

int opus_repacketizer_out_range(OpusRepacketizer* repacketizer, int begin, int end, unsigned char* data, int maxlen)
{
    return opus_repacketizer_out_range_impl(repacketizer, begin, end, data, maxlen, 0, 0);
}
