/**
  ******************************************************************************
  * @file    network_data_params.c
  * @author  AST Embedded Analytics Research Platform
  * @date    2026-12-04T07:51:02+0100
  * @brief   AI Tool Automatic Code Generator for Embedded NN computing
  ******************************************************************************
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */

#include "network_data_params.h"


/**  Activations Section  ****************************************************/
ai_handle g_network_activations_table[1 + 2] = {
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
  AI_HANDLE_PTR(NULL),
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
};




/**  Weights Section  ********************************************************/
AI_ALIGNED(32)
const ai_u64 s_network_weights_array_u64[417] = {
  0x3629e9d4c7b1dc27U, 0x422537f00402290dU, 0xc631f8f10365c431U, 0x2edd01681bf9b129U,
  0x4ea7bf3403faeb19U, 0xd3e22ee024ffe761U, 0xf7e4e304eb41f53aU, 0x1dc54d7f0a132632U,
  0x181c170e1bfaa7U, 0xc1e490c807e52224U, 0xe31904f40883d47fU, 0x1fc653e3db29fe2eU,
  0x21ca0959cdd8dbffU, 0x26210fda1828cdc5U, 0xe5fc00ee02e2e512U, 0x1f13dfde041e03b5U,
  0x1d0e18e3dafd2008U, 0x2121314474930aeU, 0xd60512f4b9f26c28U, 0x332eff8219a1fed0U,
  0xfadfe196b281ca0cU, 0xc72962331202cd39U, 0x14fcc1df242ef0cfU, 0xdbd33866b889380cU,
  0x1d50ce02b8e6120eU, 0x1d112449220662e0U, 0xb5ecd1d7e7170164U, 0x5bff3227212b25d5U,
  0x1fc94448811a1b45U, 0xfc0627f311092ddfU, 0x10042514d72feee5U, 0xd61efabeed2357ceU,
  0xf71a0b302828d731U, 0x357581d960eee4f1U, 0x22e60f3100bd16d4U, 0x13c2a9ccfcfbff3aU,
  0xde918e4b6f2f00fU, 0xe0e4f322e604010cU, 0x2ffb02ebdd2201e6U, 0x14f3ad3b1310eddaU,
  0x4437aff519dbf5f5U, 0xed156523016bea7fU, 0xef24fbeb431015fdU, 0xfde9eef2cc1a3dc2U,
  0x1be2d7295a6a5d21U, 0x26270f4af8dbb8ffU, 0x3130c00ed8da1408U, 0x361952486f6d1fdbU,
  0x214bdf2575f5f00dU, 0xe3f0671ce3281203U, 0x39e037e6e1d0fabaU, 0x8f5f3aa03252fe7U,
  0x92312ec1fcddb4cU, 0xe7c31eb9e9e14216U, 0x1eac130181bfaa20U, 0xf42b243025ede83eU,
  0xa8ee1cc037ff5c4U, 0xd9031d2ce319d5faU, 0x1ddcf4d749d61d16U, 0x3516ef9cdc0f0b3cU,
  0x591c412ed9aaab9aU, 0xe342dc5ecbfcb79U, 0x851723eb60eedbefU, 0xf9f1282bfdea2124U,
  0x81d11f8f024c2d1U, 0x1201fffa02f71bffU, 0xecc9e4813b08101fU, 0x2dbe8cf0bf3f80bU,
  0x32d23f20d23c405U, 0x202a13022a00dff4U, 0xdbebe1a20dd6e507U, 0x18f414eceedee0deU,
  0x19f512ed012705baU, 0x15224b131ff11333U, 0x90e52dcded1ed40U, 0x444c3c2a0ee71a41U,
  0x13d4fce7dcebaa14U, 0x11aeb2ee7810c09U, 0xf3ae50bf0c0a09c8U, 0x957facccd7d0aeccU,
  0x48fcfef306e812e9U, 0xfd80328da4efa19U, 0x1e431d0a332d191bU, 0x1afbef1b3b851293U,
  0xd7d6fde3f61915eeU, 0x50221d213212ce5U, 0xa0d05460a0b1be5U, 0xd0ce2de20efbbcU,
  0x39fe542cebe737d7U, 0xc4631853051eb12bU, 0xddf623c9aefdd018U, 0xe0c9f381b3eb933dU,
  0x291b19362145fe40U, 0x326d0b3e0fccf720U, 0x2434e5451f25769cU, 0xfe0e32e0482ffe39U,
  0x1f20093e3bec2a08U, 0x8d7f2fbb1dbb8e3U, 0x23fe7180df00a50U, 0xd2cfcfd807fc1828U,
  0xbb0e1bc4f9bab0f0U, 0xd0532f0bebf11e09U, 0x2b1e13dd04df3b7fU, 0xcdee1ddad6c311f2U,
  0x11fcbb40ebaf36b4U, 0xc02601e6351f6022U, 0x221a68601d2558f8U, 0x1f3612f7297fe242U,
  0x1469a4d822101f31U, 0xc81204febd4729f8U, 0x1923010a0306b962U, 0x520e27a745ec44c2U,
  0xc9311b1cd1e255c7U, 0x54f5028dbe069cbfU, 0xf67f234ccc2bdfcaU, 0xf62de50e063175baU,
  0xb28afdeadf7e9efU, 0xc20605f1abc7c6d3U, 0x17f5b71dcf282129U, 0x111308dc26393af5U,
  0x2ce391421d21b6bU, 0xc60bf1edc3ede1f8U, 0xe5edd1f7d481311dU, 0xfef707e0e60fe31bU,
  0xe139e3151921fbefU, 0x2b354503e7143d01U, 0x45d00000533U, 0xc7b00003299U,
  0xfffff9b7fffffbc9U, 0x4730000208aU, 0x163a00000a14U, 0x1a9d0000211dU,
  0xfffff64500001a74U, 0x172e00002d30U, 0x81c2b1d1fed81115U, 0xae28d715c5b859dbU,
  0xe0cf3011374f3d2U, 0x3c7c9e110315be10U, 0xdeb5c8f0ca060fddU, 0xda12d53c035f10a7U,
  0x1625c228c84317b5U, 0xbfab22f7120210f2U, 0xfa25a5010323bac0U, 0x81cb0ed9bdacde2bU,
  0xc501dcde4227d91eU, 0xec2b05e308a565cdU, 0xe5b9e6da6c28cf3cU, 0xc10df50ef8b8d1e9U,
  0x32d750aeeb119ac5U, 0xeb6b4320a3d0c630U, 0xeb3f7f26f811e0d1U, 0xfb170676ba04e2d3U,
  0xe128faf825e5a81fU, 0x2003211711d5bce9U, 0xd20b2fe72ae0a715U, 0xda3439ce8112588bU,
  0xf5f60c130d3ee733U, 0xf43be2f7ecd8de13U, 0xd7dd06ea1300b045U, 0x29f82730140fd7abU,
  0xdcdc1d040ca9d645U, 0xd0470dcbe12f7fc0U, 0x315eb48f54ad62eU, 0x4331b5f31b068b28U,
  0x16bdf90809a1c729U, 0x7e21b0e4126a1f0U, 0xafd806ad419bdb3cU, 0x9a3435d1ad814fb5U,
  0xfd20276e010ed63dU, 0xf8eee7e32b0e9fd2U, 0xa4be1618528102U, 0xf8af559af6ad1116U,
  0x3d8f2b71b351828U, 0xfa3c05c91ebeee34U, 0xcd1857060f459325U, 0x2c3724e406a76f34U,
  0xf22714e71618b911U, 0x2525af41089c8100U, 0xc9dec0cb48e1befcU, 0xfdefd7d1944903b3U,
  0xdcb01cebf221e209U, 0x1f3ec9f007e4fa1aU, 0xf4e319b660aab30aU, 0xf21246ebd9de04bcU,
  0xf2cafa57038ff05fU, 0x160ee40b24ce42f6U, 0xb74709c52de1e252U, 0x2f42eb19da8100e5U,
  0x2de712d48df439e7U, 0xf0a01ee8e122f030U, 0x35f0bef6dd0504caU, 0x24ba3bd00fbe8134U,
  0x2bef6f8fed03aedU, 0xa7ccfc0fac2a34e6U, 0xbf0df8e3d3233ad8U, 0xc11dde0249442ed9U,
  0x9e18a502e1fdba81U, 0xa2fff4f5e8ba571dU, 0xcc01c5dddf86f400U, 0xf2f525931c9f251bU,
  0xfafc3bd9b7133df2U, 0x9811fee9e00adfbdU, 0x9c00bb4b3318b3cfU, 0xa587d61afebfdbf0U,
  0x9742f7ea26b88122U, 0x65acfee0eff3725U, 0xf51b51dc111c2824U, 0xe43204d1ed26272eU,
  0x62e910fa43f6051bU, 0x247f120dfeea7cbdU, 0x18d3fa1afbd852ffU, 0xef14fe2154314106U,
  0xefb0d64983bb161aU, 0x2aaa040213eeec0eU, 0x2ff17fa7d5eef4b8U, 0x18e64dddd0e4d6f0U,
  0x19fcc0a926d4e572U, 0x3333e357c8e16ca6U, 0x23f02c0ee1dbf72cU, 0x2ecc58261c1f6cebU,
  0x25525aeb1dfcf514U, 0xa64f3a36240a7501U, 0x87f271f182103f9U, 0x1f07451adb270440U,
  0x15e5edfe04c4d125U, 0x13ea2c162907a531U, 0xbcb022e74296fff5U, 0xc0103f0db9be7faaU,
  0xc8531a2335fdb5fdU, 0x2d1cc80ef3f2d700U, 0x1f36ccf8124fba5aU, 0x7159b0e8f0dd9eacU,
  0x2c833723814d3112U, 0x1be4c5db277aced6U, 0xb400d5179cdf13eeU, 0x40a62faa591bf10U,
  0xeacb40ea68919b49U, 0x8c2c2aaa114033b6U, 0x527f2163df31e677U, 0x3b2fd0c3c2125be9U,
  0x52171a31e33dc309U, 0x43280f404ef09fe9U, 0x1feb41d2fe2144efU, 0x53fa0460ca13f436U,
  0xe2240d546dec4cb8U, 0x2f59d60203fe64f6U, 0x7ffdf40ca109c0c6U, 0xb4f83c3938d80832U,
  0x2fc1e5ba7139e15cU, 0xcc3210855d084600U, 0xec011a0a742aa622U, 0x16110af610c8e45bU,
  0xb50d3c2681261edfU, 0x14f64a3a0cdb2349U, 0xa10ce617af3c3e28U, 0xe38df82ceeef34e5U,
  0xfb859e27eb21ad1dU, 0xa69f192ac50d9cbfU, 0x81ff23a0da0d1dd6U, 0x99adccd9c0c71922U,
  0xf038b1fbe63bd91dU, 0x81141ce019c5e00cU, 0x389d36c61db721afU, 0xf85adf094ed3daf4U,
  0x2d3ba52a611b87b7U, 0xebe1bdcf64d06fbbU, 0x45e5131effdc22cfU, 0xed4e1d43f8f7c1a8U,
  0xeb273bd1f004d3edU, 0x264d01397f5dcb03U, 0xd3faf20c2a1c1de2U, 0x30ebb72145f9cb24U,
  0xc2900700efe2e420U, 0xfef4c43704d67fddU, 0xea25a2242c3ed63bU, 0x144c1843cd25b007U,
  0x95b7ff21d7f5c5fdU, 0x2ef5efe0e57768b0U, 0xcfb745d624f5cb3fU, 0x573d28371977c442U,
  0x4abb9b9e3c2ed3e4U, 0x43bee7028c1af4a9U, 0xe87f8c2bb85ade0cU, 0xb905c6e6631dea69U,
  0xa199ff3bbde10746U, 0x243f811511405f8bU, 0x528eb0b0365dcf7U, 0x2e5aff25b60cd4e9U,
  0xb8d11b2e9c02cc20U, 0x13b9f4e61f483d94U, 0xec1aaa54f8fb21c8U, 0xfae712814bec0b29U,
  0xd911c53b8d0b0fbdU, 0x41f10b325fddc27U, 0xe21deafa1d2fd0e7U, 0xd2c7fbb3040f2e3eU,
  0x3c91c060614df0eU, 0x1d2cf2102a05cc05U, 0x8aadf3ad1886fbf0U, 0xc9110b21b3d96981U,
  0xca27043f2737980bU, 0x213ef020eeec09d5U, 0x69eb024a479128caU, 0xf64ab9abbdf170c9U,
  0xdbddd45a09f366ceU, 0xc7d73d35ca1bc5a7U, 0x2610ea3cf1eb0a8cU, 0xdfcd15cf4ef3e981U,
  0x971f72b9f52f9ae9U, 0x419956bc27adbc61U, 0x45092a37d141baedU, 0x1fd91376db6dbd24U,
  0x2bc3da4769816798U, 0xfa14233fc40430fbU, 0x190297761811b1d6U, 0xf12d34c950e255d9U,
  0xd5e01525d638920eU, 0x9b26490b098141ffU, 0x1fb827bc0eeedd6fU, 0xc42128d1d9bad31bU,
  0xcedd19e6fba7d803U, 0xefedb90e0ec858c9U, 0xda2dfe0f2d4599f1U, 0x3073bc0bd2e3a0c3U,
  0xc2a70117c83dcc28U, 0x321ee2f90e7f5d1aU, 0x55700000968U, 0xfffffe0200000593U,
  0xfffffbc8ffffff79U, 0x1c800000120U, 0xfffffbe5ffffff46U, 0xfffff1fafffff90dU,
  0xcafffffe3fU, 0xffffff1b00000171U, 0x1c4fffffea6U, 0x14500000132U,
  0xfffffb3afffff7a1U, 0x929ffffff26U, 0x3010000019cU, 0xffffff7a000004b3U,
  0xffffff51fffff9b0U, 0x67a00000243U, 0xd18d33a43e81f962U, 0xeba3d1b56ee0cebfU,
  0x68f3da1d1d6bf4c6U, 0x9a54733a7c4482f8U, 0xa157af14afbf85dU, 0x6426c9dcf2f629d9U,
  0x4df9bf2af6f043ffU, 0x7f05c4ee43c25617U, 0xd63f96ced347089aU, 0xdbef152e1f22110aU,
  0x811bff0837fedef7U, 0x881a0522c846191cU, 0x73db3d2a0716f045U, 0x3843cfce2a052a4eU,
  0x7f1cd5cbc911fde1U, 0x3bd413c577c7192dU, 0x3f285f590011ee41U, 0x7f08e00533050040U,
  0x7dc1d337c213402fU, 0x2bdef5f75dcd3af1U, 0x41be761923072b7fU, 0x2438bcfae90e2b3cU,
  0x34f3c224f8e2fc19U, 0x622629d854db63c5U, 0x9ef5f4905d2ba24U, 0x68062fceca082f54U,
  0x541325c92dc43835U, 0x7ffe000d14beeabcU, 0xc3ca81ae9bbccaffU, 0x26178945040ed45bU,
  0x69eba22a1725cbb2U, 0xf75137abbb9222e3U, 0xaf348dd50e20e781U, 0xcf0ffe252031fde5U,
  0xc247f6e1274410daU, 0xa61e4bcfa9f9c708U, 0xe3e7fc818b633fa0U, 0x2f84c6e354e3e8b6U,
  0xe0518700f727d830U, 0xa7523f9587b49c64U, 0x32889fb04c9846ceU, 0x5aa5dac3ba02c664U,
  0xe61119ff698939aeU, 0x17a01dc17f7c86adU, 0x55ef49471cc2fd60U, 0x6031f1253a2afe1aU,
  0x7fefbdd5ce2a0848U, 0x50e0f7ce70def2cbU, 0xef05a7ec212737a0U, 0xab1d09df2ccfd9daU,
  0x81233321423c09c0U, 0xa32005f4d34b0000U, 0xe4cf9cf7edeeb270U, 0x81c0471d572f1751U,
  0xe2416355ecdea184U, 0x3a9599f7e9cddfa8U, 0xf4ff9efef31429a8U, 0xad2e170e00f7eaf8U,
  0x81ed11ec2e1e29f2U, 0x96f0fae2bd11021aU, 0xfd419214d7312da8U, 0xc22c373deb3121feU,
  0x8111f40a052e27cbU, 0xa8420d1df10fad34U, 0x30ffffffc0U, 0xffffffcd000002bcU,
  0x7e000000c9U, 0xffffff03000000fcU, 0xfffffe3700000182U, 0x2fffffff8aU,
  0xfffffeb8000001c2U, 0xd60000020cU, 0x3a7b607a6fc67641U, 0x8197e5ad69c82493U,
  0xffffff86U,
};


ai_handle g_network_weights_table[1 + 2] = {
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
  AI_HANDLE_PTR(s_network_weights_array_u64),
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
};

