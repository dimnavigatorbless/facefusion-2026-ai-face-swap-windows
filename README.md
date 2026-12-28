<p align="center"><img src="screenshots/logo.png" alt="FaceFusion 2026 logo" width="96"></p>
<h1 align="center">FaceFusion 2026</h1>
<p align="center">Open-source face manipulation platform for Windows, with face swap, lip sync, face enhancer and background remover running locally through ONNX Runtime</p>
<p align="center"><b>FaceFusion 2026 3.10.1 — free download for Windows 10/11 (full version, offline installer, x64) · Updated December 2026</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-MIT-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-3.10.1-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_facefusion-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

FaceFusion is an open-source face manipulation platform maintained by Henry Ruhs at github.com/facefusion/facefusion. On 28 December 2026 the repository showed 31,336 stars, 5,143 forks and no open issues, with the last push on 27 December 2026. The current release is 3.10.1, published on 19 December 2026. The project is distributed under the OpenRAIL-AS license, and the individual models carry their own licenses, listed on the documentation site docs.facefusion.io.

The work happens in processors that can be chained in one pass: face_swapper swaps one face or several faces between images, videos or live webcam frames, deep_swapper handles model-based swaps, face_enhancer restores detail with CodeFormer, GFPGAN or GPEN models, lip_syncer animates the mouth from an audio track, background_remover replaces or removes the backdrop, and frame_enhancer, frame_colorizer, expression_restorer, age_modifier, face_editor and face_debugger fill in the rest. The face swapper alone ships fourteen models, from inswapper_128 to simswap_unofficial_512, hyperswap and alphaface_256, with a pixel boost up to 1024x1024.

Everything runs locally. Inference goes through ONNX Runtime and picks an execution provider for the machine: CUDA or TensorRT on NVIDIA, DirectML on Windows, ROCm and MIGraphX on AMD, OpenVINO on Intel, CoreML on Apple Silicon, or plain CPU. Video handling is built on FFmpeg, which is also what decode and encode go through, including AV1 and high dynamic range footage in recent versions. Nothing is uploaded anywhere; the only download is the model files, fetched once into the local assets folder.

Three ways to drive it. The Gradio UI opens at localhost:7860 with a default layout for interactive runs, a jobs layout with a queue of saved jobs, a benchmark layout that measures speed per resolution, and a webcam layout for live use. The command line covers the same options through commands such as run, headless-run, batch-run and the job-* family, and facefusion.ini stores default values so long argument lists are not needed. A Windows installer and a macOS installer are offered for people who do not want to set up conda by hand.

This page covers the Windows install path: requirements, the steps from conda to a first swap, real screenshots from the official documentation and a short FAQ. The project asks users to respect the licenses of the bundled models and the consent of people in the footage they process.

## Screenshots

![FaceFusion 3.10 main window with the processors panel, source and target file previews, frame preview and face swapper, face enhancer, face selector and face masker settings](screenshots/facefusion-2026-2.jpg)

![FaceFusion benchmark layout listing test videos from 240p to 2160p with cycle count, average run time, fastest and slowest runs and relative FPS](screenshots/facefusion-2026-1.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_facefusion-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features


- **Face swapper with fourteen models:** Swap one face or every face in an image or video. Models include inswapper_128 and its fp16 variant, simswap_256, simswap_unofficial_512, ghost_1/2/3_256, hififace_unofficial_256, hyperswap_1a/1b/1c_256, uniface_256, blendswap_256 and alphaface_256, with a pixel boost from 128x128 to 1024x1024 for sharper results on large faces.
- **Face enhancer, editor and restorer:** The enhancer rebuilds facial detail with CodeFormer, GFPGAN 1.2 to 1.4, GPEN BFR at 256 to 2048, or RestoreFormer++. Face editor changes expression, pose and region attributes, expression restorer repairs motion blur, and the age modifier shifts apparent age with the fran model.
- **Lip sync and voice extraction:** Drive a talking head from an audio file or video: lip_syncer aligns mouth movements to speech while the voice extractor pulls the vocal track first. Useful for dubbing, localization and avatar clips.
- **Background remover and frame upscaling:** Strip the background or fill it with a solid color using BiSeNet or the corridor_key and ben_3 models, with a despill color to clean edges. Frame enhancer and frame colorizer upscale or colorize whole frames, not just the face.
- **Gradio UI with four layouts:** The default layout shows source and target previews, processor toggles and model pickers side by side. Extra layouts add a saved job queue, a benchmark table and a live webcam mode, selectable with --ui-layouts.
- **CLI, batch and headless runs:** Every UI option has a command line equivalent. Commands include run, headless-run, batch-run, benchmark, and job-create, job-submit, job-run and job-retry for queued work, so long jobs run without a browser.
- **Hardware acceleration:** Execution providers cover CPU, CUDA, TensorRT, DirectML, ROCm, MIGraphX, OpenVINO and CoreML. The installer takes the target as a positional argument, for example python install.py cuda@12 or directml, and picks matching ONNX Runtime builds.
- **One configuration file:** facefusion.ini stores defaults for paths, processors, execution threads, output quality and UI choices, so a working setup carries over between runs. Command line flags override it when needed.

## What's new in 3.10.1

- **Face swapper with fourteen models**
- **Face enhancer, editor and restorer**
- **Lip sync and voice extraction**
- **Background remover and frame upscaling**

## How to install

1. Install the prerequisites from an elevated terminal on Windows: winget install -e --id Git.Git, then Miniconda3 at version py312, then Gyan.FFmpeg 7.0.2. Close and reopen the terminal so PATH picks them up.
2. Create the environment: conda init --all, then conda create --name facefusion python=3.12 pip=25.0 and conda activate facefusion. Clone the repository with git clone https://github.com/facefusion/facefusion and enter the folder.
3. Install the application for your GPU: python install.py cuda@12 for NVIDIA, python install.py directml for other Windows GPUs, or python install.py default for CPU. The script installs requirements and the matching onnxruntime build.
4. Start the UI with python facefusion.py run --open-browser, or without the browser and pick a layout such as python facefusion.py run --ui-layouts default jobs. The first run downloads the models into the assets folder; the web interface listens on localhost:7860.
5. Pick source and target files, toggle processors, choose models, then press Start. For long work use Add to queue with the jobs layout, or run the same arguments headless with python facefusion.py headless-run --source src.jpg --target trg.mp4 --processors face_swapper face_enhancer --output-path out.mp4.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit. Recent Linux and macOS releases are supported upstream with the same commands | Windows 11 x64 with PowerShell |
| Python | Release 3.10.0 raised the minimum to Python 3.12. The documentation creates a conda environment with python=3.12 and pip=25.0 | Python 3.12 in a dedicated conda environment |
| Prerequisites | Git, Miniconda and FFmpeg. The Windows page installs them with winget: Git.Git, Anaconda.Miniconda3 py312 and Gyan.FFmpeg 7.0.2 | FFmpeg 7.0.2 on PATH |
| Graphics (VRAM) | The FAQ treats 8 GB of VRAM as the bare minimum and 12 GB or more as comfortable. CPU inference works but is slow | NVIDIA RTX with CUDA 12 and 12 GB VRAM |
| Processor | Any modern x64 CPU. Execution threads default to 4 and can be raised to 32 for CPU runs | 6 cores or more |
| Memory (RAM) | 16 GB is a sensible baseline for 1080p video. Frame distribution and the memory workflow strategy keep peaks down on smaller machines | 16 GB or more |
| Disk Space | A few GB for the conda environment and the downloaded ONNX models, plus room for temp frames under the .facefusion folder in the system temp directory | SSD with 15 GB free |
| Network | Needed once to clone the repository, install packages and download models. After that the pipeline runs offline | Broadband connection for the first run |

## Compatibility

- Windows 10 and Windows 11 x64, with CUDA, TensorRT or DirectML builds; Linux and macOS are supported upstream
- NVIDIA CUDA 12 and 13 install options through python install.py cuda@12 or cuda@13, plus TensorRT
- AMD through ROCm and MIGraphX on Linux; Intel through OpenVINO; Apple Silicon through CoreML
- Input formats that FFmpeg decodes: MP4, MKV, MOV, WebM, ProRes and AV1, plus PNG, JPEG and WebP images
- Multiple faces per frame through the face selector modes reference, many, one or auto, with face tracker, masker, parser and occluder models
- PNG, JPEG, WebP, MP4, MKV, WebM and GIF output, with configurable image quality and alpha channel support

## FAQ

<details>
<summary>Is FaceFusion free to use?</summary>

The code is released under the OpenRAIL-AS license, which allows use under attached use restrictions. The bundled models have their own licenses, some MIT, some OpenRAIL-M and some non-commercial, and the documentation lists each one. This repository documents the Windows install and is not the official release.

</details>

<details>
<summary>Which version is current in December 2026?</summary>

3.10.1, released on 19 December 2026. It fixed CoreML performance for the gfpgan and kim_vocal models and a stale inference provider cache. The 3.10.0 release before it raised the minimum Python version to 3.12 and added the ben_3 background removal model.

</details>

<details>
<summary>How much VRAM do I need?</summary>

The FAQ names 8 GB as the bare minimum and says 12 GB or more works fine. Bigger face swapper models, pixel boost above 512x512, frame enhancement and 4K targets all raise the ceiling. CPU inference is supported but takes far longer per frame.

</details>

<details>
<summary>Can it run without a GPU?</summary>

Yes. Install with python install.py default and inference falls back to the CPU execution provider. Expect minutes per second of video at default settings, and lower the resolution, pixel boost and processor list to keep runs practical.

</details>

<details>
<summary>Where are temporary files stored?</summary>

Temp frames and working files go to a .facefusion folder inside the operating system temp directory. The workflows are disk based or memory based depending on --workflow-strategy, so freeing that folder helps when disk space is tight.

</details>

<details>
<summary>Why does processing stop at 100% analysing?</summary>

The content analyser refuses NSFW material by design. Cropping or choosing other footage is the way around it, not a setting.

</details>

<details>
<summary>Is a Windows installer available?</summary>

Yes. The project links a Windows installer and a macOS installer from the README for users who prefer not to manage conda manually. The installer is the vendor's own download; this page describes the manual conda route instead.

</details>

<details>
<summary>Where can I download FaceFusion 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the FaceFusion 2026 3.10.1 offline installer guide for Windows 10/11 (x64) with system requirements, screenshots and FAQ. Keywords: facefusion 2026 free download, facefusion 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_facefusion-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>


*Search tags: facefusion 2026 · facefusion 2026 free download · facefusion 2026 full version · facefusion 2026 offline installer · facefusion 2026 windows 11 · facefusion 2026 windows 10 · facefusion 2026 setup · facefusion 2026 x64*

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the MIT License. Copyright (c) 2026 Ivan Rozhkov.
