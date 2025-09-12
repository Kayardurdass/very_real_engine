/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics_pipeline.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 15:01:54 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/12 22:46:31 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"
#include "utils.h"

static VkShaderModule	create_shader_module(t_renderer *renderer, const char *code, int code_size)
{
	VkShaderModuleCreateInfo	create_info = {
		.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
		.codeSize = code_size,
		.pCode = (const u_int32_t*)code,
	};
	VkShaderModule				shader_module;
	VkResult					result;
	result = vkCreateShaderModule(renderer->device, &create_info, NULL, &shader_module);
	if (result != VK_SUCCESS)
		return (ERROR(string_VkResult(result)), (VkShaderModule){0});
	return (shader_module);
}

void	setup_attribute_description(t_renderer *renderer)
{
	renderer->binding_description = (VkVertexInputBindingDescription){
		.binding = 0,
		.stride = sizeof(t_vertex),
		.inputRate = VK_VERTEX_INPUT_RATE_VERTEX
	};
	renderer->attribute_descriptions[0] = (VkVertexInputAttributeDescription){
		.binding = 0,
		.location = 0,
		.format = VK_FORMAT_R32G32B32_SFLOAT,
		.offset = offsetof(t_vertex, pos),
	};
	renderer->attribute_descriptions[1] = (VkVertexInputAttributeDescription){
		.binding = 0,
		.location = 1,
		.format = VK_FORMAT_R32G32B32_SFLOAT,
		.offset = offsetof(t_vertex, normal),
	};
	renderer->attribute_descriptions[2] = (VkVertexInputAttributeDescription){
		.binding = 0,
		.location = 2,
		.format = VK_FORMAT_R32G32_SFLOAT,
		.offset = offsetof(t_vertex, tex_coord),
	};
}

bool	create_graphic_pipeline(t_renderer *renderer)
{
	char	*vert_shader_code;
	char	*frag_shader_code;
	int		vert_shader_len;
	int		frag_shader_len;
	VkShaderModule	vert_shader_module;
	VkShaderModule	frag_shader_module;
	vert_shader_code = ft_readbin("./src/shaders/basic.vert.spv", &vert_shader_len);
	if (!vert_shader_code)
		return (ERROR("Failed to get shader: ./src/shaders/basic.vert.spv"));
	frag_shader_code = ft_readbin("./src/shaders/basic.frag.spv", &frag_shader_len);
	if (!frag_shader_code)
		return (ERROR("Failed to get shader: ./src/shaders/basic.frag.spv"));
	vert_shader_module = create_shader_module(renderer, vert_shader_code, vert_shader_len);
	frag_shader_module = create_shader_module(renderer, frag_shader_code, frag_shader_len);
	if (vert_shader_module == 0 || frag_shader_module == 0)
		return (ERROR("failed to create shaders module"));
	VkPipelineShaderStageCreateInfo			vert_shader_info = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
		.stage = VK_SHADER_STAGE_VERTEX_BIT,
		.module = vert_shader_module,
		.pName = "main"
	};
	VkPipelineShaderStageCreateInfo			frag_shader_info = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
		.stage = VK_SHADER_STAGE_FRAGMENT_BIT,
		.module = frag_shader_module,
		.pName = "main"
	};
	VkPipelineShaderStageCreateInfo			shader_stages[] = {vert_shader_info, frag_shader_info};
	VkDynamicState							dynamic_states[] = {
		VK_DYNAMIC_STATE_VIEWPORT,
		VK_DYNAMIC_STATE_SCISSOR
	};
	VkPipelineDynamicStateCreateInfo		dynamic_state_info = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
		.dynamicStateCount = 2,
		.pDynamicStates = dynamic_states
	};
	setup_attribute_description(renderer);
	VkPipelineVertexInputStateCreateInfo	vertex_input_info = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
		.vertexBindingDescriptionCount = 1,
		.vertexAttributeDescriptionCount = 3,
		.pVertexAttributeDescriptions = renderer->attribute_descriptions,
		.pVertexBindingDescriptions = &renderer->binding_description,
	};
	VkPipelineInputAssemblyStateCreateInfo	input_assembly_info = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
		.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
		.primitiveRestartEnable = VK_FALSE,
	};
	VkViewport								viewport = {
		.x = 0.0f,
		.y = 0.0f,
		.width = (float)renderer->swap_chain_image_extent.width,
		.height = (float)renderer->swap_chain_image_extent.height,
		.minDepth = 0.0f,
		.maxDepth = 1.0f,
	};
	VkRect2D								scissor = {
		.offset = {0, 0},
		.extent = renderer->swap_chain_image_extent,
	};
	VkPipelineViewportStateCreateInfo		viewport_state = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
		.viewportCount = 1,
		.pViewports = &viewport,
		.scissorCount = 1,
		.pScissors = &scissor,
	};
	VkPipelineRasterizationStateCreateInfo	rasterizer_info = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
		.depthClampEnable = VK_FALSE,
		.rasterizerDiscardEnable = VK_FALSE,
		.polygonMode = VK_POLYGON_MODE_FILL,
		.lineWidth = 1.0f,
		.cullMode = VK_CULL_MODE_NONE,
		.frontFace = VK_FRONT_FACE_CLOCKWISE,
		.depthBiasEnable = VK_FALSE,
		.depthBiasConstantFactor = 0.0f,
		.depthBiasClamp = 0.0f,
		.depthBiasSlopeFactor = 0.0f,
	};
	VkPipelineMultisampleStateCreateInfo	multisampling_info = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
		.sampleShadingEnable = VK_FALSE,
		.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
		.minSampleShading = 1.0f,
		.pSampleMask = NULL,
		.alphaToCoverageEnable = VK_FALSE,
		.alphaToOneEnable = VK_FALSE,
	};
	VkPipelineColorBlendAttachmentState		color_blend_attachment = {
		.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT,
		.blendEnable = VK_FALSE,
		.srcColorBlendFactor = VK_BLEND_FACTOR_ONE,
		.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO,
		.colorBlendOp = VK_BLEND_OP_ADD,
		.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE,
		.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO,
		.alphaBlendOp = VK_BLEND_OP_ADD,
	};
	VkPipelineColorBlendStateCreateInfo		color_blending_info = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
		.logicOpEnable = VK_FALSE,
		.logicOp = VK_LOGIC_OP_COPY,
		.attachmentCount = 	1,
		.pAttachments = &color_blend_attachment,
		.blendConstants[0] = 0.0f,
		.blendConstants[1] = 0.0f,
		.blendConstants[2] = 0.0f,
		.blendConstants[3] = 0.0f,
	};
	VkPipelineDepthStencilStateCreateInfo	depth_stencil_info = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
		.depthTestEnable = VK_TRUE,
		.depthWriteEnable = VK_TRUE,
		.depthCompareOp = VK_COMPARE_OP_LESS,
		.depthBoundsTestEnable = VK_FALSE,
		.stencilTestEnable = VK_FALSE,
	};
	// VkDescriptorSetLayout					layouts[] = {renderer->global_descriptor_set_layout, renderer->model_descriptor_set_layout, renderer->mesh_descriptor_set_layout};
	VkPipelineLayoutCreateInfo				pipeline_layout_info = {
		.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
		.setLayoutCount = 0,
		.pSetLayouts = NULL,
		.pushConstantRangeCount = 0,
		.pPushConstantRanges = NULL,
	};
	VkResult								result;
	result = vkCreatePipelineLayout(renderer->device, &pipeline_layout_info, NULL, &renderer->pipeline_layout);
	if (result != VK_SUCCESS)
		return (ERROR(string_VkResult(result)));
	VkGraphicsPipelineCreateInfo			pipeline_info = {
		.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
		.stageCount = 2,
		.pStages = shader_stages,
		.pVertexInputState = &vertex_input_info,
		.pInputAssemblyState = &input_assembly_info,
		.pViewportState = &viewport_state,
		.pRasterizationState = &rasterizer_info,
		.pMultisampleState = &multisampling_info,
		.pDepthStencilState = &depth_stencil_info,
		.pColorBlendState = &color_blending_info,
		.pDynamicState = &dynamic_state_info,
		.layout = renderer->pipeline_layout,
		.renderPass = renderer->render_pass,
		.subpass = 0,
		.basePipelineHandle = VK_NULL_HANDLE,
		.basePipelineIndex = -1,
	};
	result = vkCreateGraphicsPipelines(renderer->device, VK_NULL_HANDLE, 1, &pipeline_info, NULL, &renderer->graphics_pipeline);
	if (result != VK_SUCCESS)
		return (ERROR(string_VkResult(result)), false);
	vkDestroyShaderModule(renderer->device, vert_shader_module, NULL);
	vkDestroyShaderModule(renderer->device, frag_shader_module, NULL);
	free(vert_shader_code);
	free(frag_shader_code);
	return (true);
}

bool	create_render_pass(t_renderer *renderer)
{
	VkAttachmentDescription	color_attachment = {
		.format = renderer->swap_chain_image_format,
		.samples = VK_SAMPLE_COUNT_1_BIT,
		.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
		.storeOp = VK_ATTACHMENT_STORE_OP_STORE,
		.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
		.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
		.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
		.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
	};
	VkAttachmentReference	color_attachement_ref = {
		.attachment = 0,
		.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL
	};
	VkAttachmentDescription	depth_attachment = {
		.samples = VK_SAMPLE_COUNT_1_BIT,
		.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
		.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
		.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
		.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
		.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
		.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
	};
	find_depth_format(renderer, &depth_attachment.format);
	VkAttachmentReference	depth_attachment_ref = {
		.attachment = 1,
		.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
	};
	VkSubpassDescription	subpass = {
		.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
		.colorAttachmentCount = 1,
		.pColorAttachments = &color_attachement_ref,
		.pDepthStencilAttachment = &depth_attachment_ref,
	};
	VkSubpassDependency		dependency = {
		.srcSubpass = VK_SUBPASS_EXTERNAL,
		.dstSubpass = 0,
		.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
		.srcAccessMask = 0,
		.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
		.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
	};
	VkAttachmentDescription	attachments[] = {color_attachment, depth_attachment};
	VkRenderPassCreateInfo	render_pass_info = {
		.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
		.attachmentCount = 2,
		.pAttachments = attachments,
		.subpassCount = 1,
		.pSubpasses = &subpass,
		.dependencyCount = 1,
		.pDependencies = &dependency,
	};
	VkResult				result;
	result = vkCreateRenderPass(renderer->device, &render_pass_info, NULL, &renderer->render_pass);
	if (result != VK_SUCCESS)
		return (ERROR("Faled to create render pass"));
	return (true);
}
